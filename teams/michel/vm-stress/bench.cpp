#include <initializer_list>
#include <new>
#include "kit.h"
#if defined( __riscv )
static const char* UNIT = "instr";
static uint64_t now() { uint32_t h, l, a; do { asm volatile( "csrr %0, minstreth" : "=r"( h ) ); asm volatile( "csrr %0, minstret" : "=r"( l ) ); asm volatile( "csrr %0, minstreth" : "=r"( a ) ); } while ( h != a ); return uint64_t( h ) << 32 | l; }
static const unsigned REPS = 3, INNER = 4;
#else
#include <algorithm>
#include <chrono>
#include <vector>
static const char* UNIT = "ns";
static uint64_t now() { return uint64_t( std::chrono::duration_cast<std::chrono::nanoseconds>( std::chrono::steady_clock::now().time_since_epoch() ).count() ); }
static const unsigned REPS = 15, INNER = 2000;
#endif
#define KEEP( x ) asm volatile( "" : : "g"( x ) : "memory" )
static PocketOS* os;
static PocketOSApplicationAbi abi;
// Best of REPS batches: the undisturbed cost of one f().
template <class F> static double cost( F f, unsigned inner = INNER ) {
    double best = 1e300;
    for ( unsigned r = 0; r < REPS; ++r ) {
        const uint64_t t = now();
        for ( unsigned i = 0; i < inner; ++i ) f();
        const double c = double( now() - t ) / inner;
        if ( c < best ) best = c;
    }
    return best;
}
static PocketOSVmInstance vm;
static bool load( Asm& a ) {
    if ( vm.state() == PocketOSVmInstanceState::Active ) vm.stop();
    const size_t n = a.done();
    if ( !vm.load( *os, "HELLO", a.b, n, allow_reg, nullptr, allow_ops, nullptr ) || !vm.start() ) {
        printf( "FATAL load status %d host %d\n", int( vm.vm().status ), int( vm.vm().host_status ) ); exit( 2 ); }
    return true;
}
static double empty_update = 0;
template <class E, class A, class D>
static void row( const char* name, E emit, size_t bytes, A viaabi, D direct, unsigned limit = 250, bool hasdirect = true ) {
    Asm a; a.halt(); a.here( 1 ); a.entry[2] = a.entry[3] = 0;
    a.entry[1] = 1;
    unsigned n = 0;
    while ( n < limit && a.fits( bytes + 1 ) ) { emit( a ); ++n; }
    a.halt(); load( a );
    const unsigned inner = INNER > 100 ? INNER / 10 : INNER;
    bool ok = true;
    const double v = ( cost( [&] { ok &= vm.update(); }, inner ) - empty_update ) / n;
    if ( !ok ) { printf( "FATAL %s status %d host %d\n", name, int( vm.vm().status ), int( vm.vm().host_status ) ); return; }
    const double x = cost( viaabi ), d = hasdirect ? cost( direct ) : 0;
    printf( "B\t%s\t%u\t%.1f\t%.1f\t%.1f\n", name, n, v, x, d );
}
static uint8_t in[512], out[512]; static size_t got; static int32_t last;
static void put( size_t at, uint32_t v ) { for ( int i = 0; i < 4; ++i ) in[at + i] = uint8_t( v >> 8 * i ); }
int main() {
    os = kit_boot(); abi = pocket_os_application_abi( *os, "HELLO" );
    auto& g = os->state_->graphics; auto* h = abi.handle; const auto call = abi.contracts->call;
    printf( "I\tunit\t%s\nI\tsizeof PocketOSVm\t%u\nI\tsizeof PocketOSVmInstance\t%u\nI\tsizeof PocketOS::State\t%u\n", UNIT, unsigned( sizeof( PocketOSVm ) ), unsigned( sizeof( PocketOSVmInstance ) ), unsigned( sizeof( PocketOS::State ) ) );
    { Asm a; a.halt(); load( a ); empty_update = cost( [] { vm.update(); } ); printf( "B\tempty update (HALT)\t1\t%.1f\t0\t0\n", empty_update ); }
    { Asm a; while ( a.fits( 8 ) ) a.k32( 0, 1 ); a.halt(); const size_t n = a.done(); static PocketOSVmInstance t;
      printf( "B\tload+validate 768 byte package\t1\t%.1f\t0\t0\n", cost( [&] { t.load( *os, "HELLO", a.b, n ); } ) ); }
    auto none = [] {};
    row( "U32_CONST", []( Asm& a ) { a.k32( 0, 7 ); }, 7, none, none, 250, false );
    row( "ADD_U32", []( Asm& a ) { a.add( 0, 4, 8 ); }, 7, none, none, 250, false );
    row( "JUMP", []( Asm& a ) { a.jump( unsigned( a.pc() ) + 3 ); }, 3, none, none, 250, false );
    row( "SYS_GET millis", []( Asm& a ) { a.u8( 7 ); a.u16( 0 ); a.u8( 1 ); }, 4, [&] { auto v = abi.system->millis( h ); KEEP( v ); }, [&] { auto v = os->clock_millis(); KEEP( v ); } );
    row( "REG_GET AUDIO/volume", []( Asm& a ) { a.reg( 4, 0, "AUDIO", "volume" ); }, 16,
        [&] { PocketOSAbiValue v; v.struct_size = sizeof v; last = abi.services->get( h, "AUDIO", 5, "volume", 6, &v ); KEEP( v ); },
        [&] { PocketOSValue v; os->app_service_get( "AUDIO", "volume", v ); KEEP( v ); } );
    row( "REG_SET AUDIO/volume", []( Asm& a ) { if ( a.pc() == 1 ) { a.u8( 6 ); a.u16( 0 ); a.u8( 2 ); a.u32( 50 ); } a.reg( 5, 0, "AUDIO", "volume" ); }, 16,
        [&] { PocketOSAbiValue v{}; v.struct_size = sizeof v; v.type = 2; v.int_value = 50; last = abi.services->set( h, "AUDIO", 5, "volume", 6, &v ); },
        [&] { os->app_service_set_checked( "AUDIO", "volume", PocketOSValue::integer( 50 ) ); }, 44 );
    row( "PIXEL", []( Asm& a ) { a.u8( 14 ); a.u16( 5 ); a.u16( 6 ); a.u16( 0xffff ); }, 7, [&] { abi.graphics->pixel( h, 5, 6, 0xffff ); }, [&] { g.pixel( 5, 6, 0xffff ); } );
    row( "RECT 32x32 filled", []( Asm& a ) { a.u8( 16 ); a.u16( 5 ); a.u16( 6 ); a.u16( 32 ); a.u16( 32 ); a.u16( 7 ); a.u8( 1 ); a.u16( 0 ); }, 14, [&] { abi.graphics->rect( h, 5, 6, 32, 32, 7, 1, 0 ); }, [&] { g.round_rect( 5, 6, 32, 32, 0, 7, true ); } );
    row( "TEXT 5 chars", []( Asm& a ) { a.u8( 2 ); a.u16( 5 ); a.u16( 40 ); a.u8( 0 ); a.u16( 0xffff ); a.u8( 5 ); for ( char c : { 'D', 'U', 'S', 'H', 'I' } ) a.u8( c ); }, 14, [&] { abi.graphics->text( h, 5, 40, 0, 0xffff, "DUSHI", 5 ); }, [&] { g.text( 5, 40, PocketOSTextSize( 0 ), 0xffff, "DUSHI" ); }, 40 );
    auto c = [&]( const char* name, unsigned op, unsigned inn, unsigned cap, auto direct, bool hd ) {
        memset( in, 0, sizeof in );
        // The input is baked into Init memory by the caller through in[].
        if ( op == POCKETOS_CONTRACT_DISPLAY_FILL_RECT ) { put( 0, 5 ); put( 4, 6 ); put( 8, 32 ); put( 12, 32 ); put( 16, 7 ); }
        if ( op == POCKETOS_CONTRACT_DISPLAY_SET_PIXEL ) { put( 0, 5 ); put( 4, 6 ); put( 8, 7 ); }
        if ( op == POCKETOS_CONTRACT_FILESYSTEM_GET_SIZE ) in[0] = 'x';
        Asm a; for ( unsigned i = 0; i < inn; i += 4 ) a.k32( i, rd32( in + i ) );
        a.halt(); a.entry[2] = a.entry[3] = uint16_t( a.pc() - 1 ); a.here( 1 );
        unsigned n = 0; while ( a.fits( 14 ) ) { a.call( op, 0, inn, 128, cap, 504 ); ++n; }
        a.halt(); load( a ); bool ok = true;
        const double v = ( cost( [&] { ok &= vm.update(); }, INNER > 100 ? INNER / 10 : INNER ) - empty_update ) / n;
        const int st = int( rd32( vm.vm().memory + 504 ) );
        const double x = cost( [&] { last = call( h, uint16_t( op ), in, inn, out, cap, &got ); } );
        const double d = hd ? cost( direct ) : 0;
        printf( "B\tCALL %s%s\t%u\t%.1f\t%.1f\t%.1f\n", name, ok && !st && !last ? "" : " (STATUS NOT OK)", n, v, x, d ); };
    c( "Timer.micros", 84, 0, 8, [&] { auto v = os->platform_.monotonic_micros( nullptr ); KEEP( v ); }, true );
    c( "Random.get", 72, 0, 4, none, false );
    c( "Power.battery", 69, 0, 1, [&] { auto v = os->state_->hw.battery_percent; KEEP( v ); }, true );
    c( "System.version", 80, 0, 64, none, false );
    c( "Display.set_pixel", 28, 12, 0, [&] { g.pixel( 5, 6, 7 ); }, true );
    c( "Display.fill_rect 32x32", 30, 20, 0, [&] { g.fill_rect( 5, 6, 32, 32, 7 ); }, true );
    kit_disk.exists = true; kit_disk.size = 100;
    c( "Filesystem.get_size", 46, 1, 5, none, false );
    { // denied by policy: how cheap is "no"
      Asm a; while ( a.fits( 14 ) ) a.call( 84, 0, 0, 128, 8, 504 ); a.halt(); const size_t n = a.done(); vm.stop(); vm.load( *os, "HELLO", a.b, n ); vm.start();
      printf( "B\tCALL denied by policy\t57\t%.1f\t0\t0\n", ( cost( [] { vm.update(); }, INNER > 100 ? INNER / 10 : INNER ) - empty_update ) / 57 ); }
    // Default policy scans 53 names: first and last entry.
    for ( auto k : { 0, 1, 2, 3 } ) { Asm a; unsigned n = 0; while ( a.fits( 23 ) && n < 32 ) { if ( k & 1 ) a.reg( 4, 0, "SYSINFO", "heap_free_bytes" ); else a.reg( 4, 0, "VIDEO", "width" ); ++n; } a.halt(); const size_t z = a.done(); vm.stop(); bool ok = vm.load( *os, "HELLO", a.b, z, k & 2 ? allow_reg : nullptr ) && vm.start();
      printf( "B\tREG_GET %s policy, %s%s\t%u\t%.1f\t0\t0\n", k & 2 ? "trivial" : "default", k & 1 ? "SYSINFO/heap_free_bytes (49/53)" : "VIDEO/width (1/53)", ok ? "" : " FAILED", n, ( cost( [] { vm.update(); }, INNER > 100 ? INNER / 10 : INNER ) - empty_update ) / n ); }
    // One legal Update at its most expensive: what the 256 budget permits.
    struct { const char* n; int k; } worst[] = { { "CLEAR", 0 }, { "RECT full screen", 1 }, { "CIRCLE r=4096 filled", 2 }, { "LINE long", 3 }, { "TEXT 255 chars large", 4 } };
    for ( auto& w : worst ) {
        Asm a; a.halt(); a.entry[1] = 1; unsigned ops = 0;
        while ( a.fits( w.k == 4 ? 268 : 20 ) ) { ++ops;
            if ( w.k == 0 ) { a.u8( 1 ); a.u16( ops ); }
            if ( w.k == 1 ) { a.u8( 16 ); a.u16( 0 ); a.u16( 0 ); a.u16( 4096 ); a.u16( 4096 ); a.u16( ops ); a.u8( 1 ); a.u16( 0 ); }
            if ( w.k == 2 ) { a.u8( 17 ); a.u16( 360 ); a.u16( 640 ); a.u16( 4096 ); a.u16( ops ); a.u8( 1 ); }
            if ( w.k == 3 ) { a.u8( 15 ); a.u16( unsigned( -4096 ) & 0xffff ); a.u16( unsigned( -4096 ) & 0xffff ); a.u16( 4096 ); a.u16( 4096 ); a.u16( ops ); }
            if ( w.k == 4 ) { a.u8( 2 ); a.u16( 0 ); a.u16( 100 ); a.u8( 2 ); a.u16( ops ); a.u8( 255 ); for ( int i = 0; i < 255; ++i ) a.u8( 'W' ); } }
        a.jump( 1 ); load( a ); const uint64_t t = now(); const bool ok = vm.update(); const double d = double( now() - t );
        printf( "W\t%s\t256 budget\t%.0f\t%s\n", w.n, d, ok ? "halted" : "budget" ); }
#if !defined( __riscv )
    { // latency distribution of a realistic Update

      Asm r; r.halt(); r.entry[1] = 1;
      r.reg( 4, 0, "POWER", "percent" ); r.reg( 4, 64, "DATETIME", "hhmm" ); r.call( 84, 0, 0, 128, 8, 504 );
      for ( int i = 0; i < 8; ++i ) { r.u8( 16 ); r.u16( 10 + 40 * i ); r.u16( 60 ); r.u16( 32 ); r.u16( 32 ); r.u16( 7 ); r.u8( 1 ); r.u16( 0 ); }
      for ( int i = 0; i < 20; ++i ) r.add( 200, 200, 204 );
      r.halt(); load( r ); std::vector<uint32_t> v( 2000000 ); bool ok = true;
      for ( auto& x : v ) { const uint64_t t = now(); ok &= vm.update(); x = uint32_t( now() - t ); }
      std::sort( v.begin(), v.end() ); auto q = [&]( double p ) { return v[size_t( p * double( v.size() - 1 ) )]; };
      printf( "L\trealistic update, n=2000000, ok=%d\tp50 %u\tp99 %u\tp99.9 %u\tmax %u\n", ok, q( .5 ), q( .99 ), q( .999 ), v.back() ); }
#endif
    puts( "DONE" ); return 0;
}
