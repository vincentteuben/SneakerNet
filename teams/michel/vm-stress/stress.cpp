// Fuzz, differential, churn and fault scenarios. argv: mode seed seconds
#include <initializer_list>
#include <new>
#include "kit.h"
#include "pocketos/contract_backends.h"
#include "pocketos/contracts/Accelerometer.h"
#include "pocketos/contracts/Audio.h"
#include "pocketos/contracts/Camera.h"
#include "pocketos/contracts/Clock.h"
#include "pocketos/contracts/Console.h"
#include "pocketos/contracts/Filesystem.h"
#include "pocketos/contracts/GPIO.h"
#include "pocketos/contracts/Gamepad.h"
#include "pocketos/contracts/Gyroscope.h"
#include "pocketos/contracts/Http.h"
#include "pocketos/contracts/Keyboard.h"
#include "pocketos/contracts/LightSensor.h"
#include "pocketos/contracts/Memory.h"
#include "pocketos/contracts/Microphone.h"
#include "pocketos/contracts/Mouse.h"
#include "pocketos/contracts/Socket.h"
#include "pocketos/contracts/Touch.h"
#include "pocketos/contracts/Vibration.h"
#include <chrono>
#include <algorithm>
#include <malloc.h>
#include <map>
#include <string>
#include <vector>
using St = PocketOSVmStatus; using IS = PocketOSVmInstanceState;
static uint64_t rs = 1;
static uint32_t rnd() { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return uint32_t( rs >> 16 ); }
static unsigned below( unsigned n ) { return rnd() % n; }
static double secs() { return std::chrono::duration<double>( std::chrono::steady_clock::now().time_since_epoch() ).count(); }
static unsigned failures = 0;
#define CHECK( x, ... ) do { if ( !( x ) ) { if ( ++failures < 20 ) { printf( "CHECK FAILED line %d %s: ", __LINE__, #x ); printf( __VA_ARGS__ ); puts( "" ); } } } while ( 0 )

// A provider that lies: counts beyond capacity, NaN, odd results, sometimes writes the full capacity.
struct Hostile final : Accelerometer, Audio, Camera, Clock, Console, Filesystem, GPIO, Gamepad, Gyroscope, Http, Keyboard, LightSensor, Memory, Microphone, Mouse, Socket, Touch, Vibration {
    int sockets = 0; uint64_t calls = 0; bool honest = false;
    uint32_t n( uint32_t cap ) { ++calls; return honest ? cap : below( 4 ) ? below( cap + 1 ) : rnd(); }
    bool b() const { return honest || rnd() % 4; }
    static float f() { switch ( rnd() % 5 ) { case 0: return __builtin_nanf( "" ); case 1: return __builtin_inff(); default: return float( int32_t( rnd() ) ) / 1000; } }
    bool get( float& x, float& y, float& z ) const override { x = f(); y = f(); z = f(); return b(); }
    bool get( float& l ) const override { l = f(); return b(); }
    uint32_t available() const override { return rnd(); }
    uint32_t write( const int16_t* s, uint32_t k ) override { volatile int16_t v = 0; for ( uint32_t i = 0; i < 2 * k; ++i ) v = s[i]; (void)v; return n( k ); }
    void clear() override {} void set_volume( uint8_t ) override {}
    uint32_t get_resolution_x() const override { return b() ? 1 + rnd() % 12 : rnd(); }
    uint32_t get_resolution_y() const override { return b() ? 1 + rnd() % 12 : rnd(); }
    bool capture( uint8_t* p, uint32_t cap ) override { memset( p, 0xcc, cap ); return b(); }
    bool get_time( Clock::Time& t ) const override { t = { uint8_t( rnd() ), uint8_t( rnd() ), uint8_t( rnd() ) }; return b(); }
    bool get_date( Clock::Date& d ) const override { d = { uint16_t( rnd() ), uint8_t( rnd() ), uint8_t( rnd() ) }; return b(); }
    bool get( Clock::DateTime& t ) const override { get_time( t.time ); return get_date( t.date ); }
    bool set_time( const Clock::Time& ) override { return b(); } bool set_date( const Clock::Date& ) override { return b(); } bool set( const Clock::DateTime& ) override { return b(); }
    int64_t now() const override { return int64_t( rs ); }
    uint32_t read( void* p, uint32_t cap ) override { memset( p, 0xcd, cap ); return n( cap ); }
    uint32_t write( const void*, uint32_t k ) override { return n( k ); }
    using R = File::Result;
    R create( const char*, const void*, uint32_t ) override { return R( rnd() % 12 ); } R read( const char*, void*, uint32_t, uint32_t& ) override { return R( rnd() % 12 ); }
    R update( const char*, const void*, uint32_t ) override { return R( rnd() % 12 ); } R get_size( const char*, uint32_t& ) const override { return R( rnd() % 12 ); }
    R remove( const char* p ) override { CHECK( !strncmp( p, "appdata/HELLO/", 14 ) && !strstr( p, ".." ), "escaped path %s", p ); return R( rnd() % 12 ); }
    R rename( const char* p, const char* q ) override { CHECK( !strncmp( p, "appdata/HELLO/", 14 ) && !strncmp( q, "appdata/HELLO/", 14 ) && !strstr( p, ".." ) && !strstr( q, ".." ), "escaped path %s %s", p, q ); return R( rnd() % 12 ); }
    R list( const char* p, ListCallback cb, void* c ) const override { CHECK( !strncmp( p, "appdata/HELLO", 13 ), "escaped %s", p ); char name[400]; for ( unsigned i = rnd() % 30; i--; ) { unsigned k = rnd() % ( b() ? 20 : 399 ); memset( name, 'a', k ); name[k] = 0; cb( name, i & 1, c ); } return b() ? R::Ok : R( rnd() % 12 ); }
    bool set_mode( uint32_t, GPIO::Mode ) override { return b(); } bool digital_read( uint32_t, bool& v ) const override { v = b(); return b(); } bool digital_write( uint32_t, bool ) override { return b(); } bool analog_read( uint32_t, uint32_t& v ) const override { v = rnd(); return b(); }
    bool get( Gamepad::State& s ) const override { s = { rnd(), int16_t( rnd() ), int16_t( rnd() ), int16_t( rnd() ), int16_t( rnd() ), uint16_t( rnd() ), uint16_t( rnd() ) }; return b(); }
    bool get( const char*, void* p, uint32_t cap, uint32_t& k, uint16_t& s, uint32_t ) override { memset( p, 0xce, cap ); k = n( cap ); s = uint16_t( b() ? 200 : rnd() ); return b(); }
    bool is_down( uint16_t ) const override { return b(); } bool read( Keyboard::Event& e ) override { e = { uint16_t( rnd() ), b() }; return b(); }
    uint64_t get_total() const override { return rs; } uint64_t get_free() const override { return rs >> ( rnd() % 3 ); }
    uint32_t read( int16_t* p, uint32_t cap ) override { memset( p, 0xcf, cap * 2 ); return n( cap ); }
    bool get( Mouse::State& s ) const override { s = { int32_t( rnd() ), int32_t( rnd() ), uint8_t( rnd() ) }; return b(); }
    using Filesystem::open;
    Socket::Handle open( Socket::Protocol ) override { if ( !b() ) return 0; ++sockets; return 7; }
    Socket::Result connect( Socket::Handle, const char*, uint16_t ) override { return Socket::Result( rnd() % 6 ); }
    Socket::Result write( Socket::Handle, const void*, uint32_t k, uint32_t& t ) override { t = n( k ); return Socket::Result( rnd() % 6 ); }
    Socket::Result read( Socket::Handle, void* p, uint32_t k, uint32_t& t ) override { memset( p, 0xd0, k ); t = n( k ); return Socket::Result( rnd() % 6 ); }
    void close( Socket::Handle ) override { --sockets; }
    uint32_t get( Touch::Contact* c, uint32_t cap ) const override { for ( uint32_t i = 0; i < cap; ++i ) c[i] = { rnd(), int32_t( rnd() ), int32_t( rnd() ) }; return b() ? rnd() % ( cap + 1 ) : rnd(); }
    bool start( uint8_t, uint32_t ) override { return b(); } void stop() override {}
};
static Hostile hostile; static PocketOSContractBackends providers; static PocketOS* os;
static bool some_ops( void*, uint16_t ) { return below( 8 ) != 0; }
static bool some_reg( void*, bool, const char*, size_t, const char*, size_t ) { return below( 8 ) != 0; }

static void random_program( Asm& a, bool pure ) {
    a.mem = uint16_t( below( 6 ) ? 512 : below( 513 ) ); if ( pure ) a.mem = 512;
    const unsigned want = 1 + below( pure ? 60 : 40 ); std::vector<unsigned> starts, fix;
    auto m = [&]( unsigned size ) { return below( a.mem > size ? a.mem - size + 1 : 1 ); };
    static const char* const regs[][2] = { { "AUDIO", "volume" }, { "VIDEO", "width" }, { "SYSINFO", "version" }, { "DATETIME", "hhmm" }, { "POWER", "percent" }, { "NOPE", "nope" }, { "ORIENT", "ax" }, { "AUDIO", "muted" }, { "SYSINFO", "target_fps" }, { "SYSREG", "count" } };
    for ( unsigned i = 0; i < want && a.fits( 80 ); ++i ) {
        starts.push_back( unsigned( a.pc() ) );
        unsigned op = pure ? ( const unsigned[] ){ 9, 10, 11, 12, 13, 20, 9, 13 }[below( 8 )] : below( 3 ) ? 0x13 : 1 + below( 20 );
        auto xy = [&] { a.u16( unsigned( int( below( 8193 ) ) - 4096 ) & 0xffff ); };
        if ( op == 0x13 ) { // disjoint spans inside memory
            const unsigned id = 1 + below( 87 ), in = below( 60 ), cap = below( 5 ) ? below( 40 ) : below( 400 );
            unsigned exact = in;
            static const uint8_t shape[] = { 0, 1, 4, 5, 8, 12, 16, 20, 2, 7, 3 }; if ( below( 2 ) ) exact = shape[below( sizeof shape )];
            a.call( id, 0, exact, 64, cap, 504 ); continue; }
        a.u8( op );
        switch ( op ) {
        case 1: a.u16( rnd() ); break;
        case 2: { xy(); xy(); a.u8( below( 3 ) ); a.u16( rnd() ); unsigned k = below( 30 ); a.u8( k ); while ( k-- ) a.u8( rnd() ); break; }
        case 3: a.u16( m( 2 ) ); break;
        case 4: case 5: { --a.n; auto& r = regs[below( 10 )]; a.reg( op, m( 44 ), r[0], r[1] ); break; }
        case 6: { a.u16( m( 44 ) ); unsigned t = below( 5 ); a.u8( t ); if ( t == 1 ) a.u32( below( 2 ) ); else if ( t == 2 ) a.u32( rnd() ); else if ( t == 3 ) a.u32( rnd() & 0xbf7fffff ); else if ( t == 4 ) { unsigned k = below( 39 ); a.u8( k ); while ( k-- ) a.u8( 1 + below( 255 ) ); } break; }
        case 7: a.u16( m( 4 ) ); a.u8( below( 5 ) ); break; case 8: break;
        case 9: a.u16( m( 4 ) ); a.u32( below( 3 ) ? below( 4 ) : rnd() ); break;
        case 10: case 11: a.u16( m( 4 ) ); a.u16( m( 4 ) ); a.u16( m( 4 ) ); break;
        case 12: fix.push_back( unsigned( a.n ) ); a.u16( 0 ); break;
        case 13: a.u16( m( 4 ) ); fix.push_back( unsigned( a.n ) ); a.u16( 0 ); break;
        case 14: xy(); xy(); a.u16( rnd() ); break; case 15: xy(); xy(); xy(); xy(); a.u16( rnd() ); break;
        case 16: { xy(); xy(); unsigned w = 1 + below( 300 ), h = 1 + below( 300 ); a.u16( w ); a.u16( h ); a.u16( rnd() ); a.u8( below( 2 ) ); a.u16( below( ( w < h ? w : h ) / 2 + 1 ) ); break; }
        case 17: xy(); xy(); a.u16( below( 200 ) ); a.u16( rnd() ); a.u8( below( 2 ) ); break;
        case 18: a.u16( m( 8 ) ); a.u8( below( 2 ) ); break;
        case 20: a.u16( m( 4 ) ); a.u16( m( 1 ) ); break;
        default: --a.n; } }
    starts.push_back( unsigned( a.pc() ) ); a.halt();
    for ( auto at : fix ) { const unsigned t = starts[below( unsigned( starts.size() ) )]; a.b[at] = uint8_t( t ); a.b[at + 1] = uint8_t( t >> 8 ); }
    for ( auto& e : a.entry ) e = uint16_t( starts[below( unsigned( starts.size() ) )] );
}
static bool leased() { return os->state_->contract_file_scope && os->state_->contract_file_scope->leased(); }
static void fuzz( double budget ) {
    uint64_t programs = 0, valid = 0, runs = 0, halted = 0, stat[10] = {}, raw = 0; const double t0 = secs();
    os->platform_.contract_backends = &providers;
    while ( secs() - t0 < budget ) {
        Asm a; const unsigned kind = below( 4 ); size_t n;
        if ( kind == 0 ) { n = below( 800 ); std::vector<uint8_t> z( n ); for ( auto& c : z ) c = uint8_t( rnd() ); if ( n > 16 && n <= 768 && below( 4 ) ) { memcpy( z.data(), "PVM1", 4 ); z[4] = 0; z[5] = 2; z[6] = uint8_t( n - 16 ); z[7] = uint8_t( ( n - 16 ) >> 8 ); }
            ++raw; PocketOSVmInstance v; if ( v.load( *os, "HELLO", z.data(), n, some_reg, nullptr, some_ops, nullptr ) ) { ++valid; v.start(); v.update(); v.stop(); } ++programs; continue; }
        random_program( a, false ); n = a.done();
        if ( kind == 1 ) for ( unsigned k = 1 + below( 4 ); k--; ) a.b[below( unsigned( n ) )] = uint8_t( rnd() );
        if ( kind == 1 && !below( 5 ) ) n = below( unsigned( n ) + 1 );
        ++programs; { std::vector<uint8_t> exact( a.b, a.b + n );
        PocketOSVmInstance v;
        const bool ok = v.load( *os, "HELLO", exact.data(), n, some_reg, nullptr, some_ops, nullptr );
        CHECK( ok || kind == 1 || a.mem < 512, "generated valid program rejected %d", int( v.vm().status ) );
        if ( !ok ) { CHECK( !v.start() && !v.update(), "ran a rejected package" ); continue; }
        ++valid; const PocketOSVm before = v.vm();
        bool alive = v.start(); PocketOSAbiEvent e{}; e.struct_size = sizeof e; e.x = int16_t( rnd() );
        for ( unsigned i = below( 6 ); alive && i--; ) alive = below( 2 ) ? v.update() : v.event( e );
        ++runs; if ( alive && below( 4 ) ) alive = v.stop();
        const auto& w = v.vm(); ++stat[unsigned( w.status ) % 10]; halted += w.status == St::Halted;
        CHECK( w.status == St::Halted || w.status == St::BudgetExceeded || w.status == St::HostFailure || w.status == St::InvalidValue, "status %d", int( w.status ) );
        CHECK( !memcmp( before.code, w.code, sizeof w.code ) && before.code_size == w.code_size && !memcmp( before.entry, w.entry, sizeof w.entry ) && before.memory_size == w.memory_size && before.budget == w.budget, "code or limits changed" );
        for ( size_t i = w.memory_size; i < sizeof w.memory; ++i ) CHECK( !w.memory[i], "wrote beyond declared memory" );
        if ( v.state() != IS::Active ) CHECK( !leased(), "lease survived state %d", int( v.state() ) ); }
        CHECK( !leased() && !kit_disk.live && !hostile.sockets, "leak after destruction files %d sockets %d", kit_disk.live, hostile.sockets );
        if ( kit_disk.size > 3000 ) kit_disk.size = 0;
        if ( !below( 5000 ) ) { kit_us += 33000; os->loop(); os->app_launch( "HELLO" ); } }
    printf( "FUZZ programs %llu (random bytes %llu) accepted %llu run %llu | halted %llu budget %llu hostfail %llu invalidvalue %llu | provider calls %llu | check failures %u\n", (unsigned long long)programs, (unsigned long long)raw, (unsigned long long)valid, (unsigned long long)runs, (unsigned long long)halted, (unsigned long long)stat[7], (unsigned long long)stat[8], (unsigned long long)stat[9], (unsigned long long)hostile.calls, failures );
}
// Independent reference interpreter, written from doc/VM_INSTRUCTIONS.md, for the pure subset.
static St reference( const Asm& a, size_t entry, uint8_t* M ) {
    const uint8_t* c = a.b + 16; size_t pc = entry; auto w = [&]( size_t p ) { return size_t( c[p] + 256 * c[p + 1] ); };
    auto get = [&]( size_t p ) { uint32_t v = 0; for ( int i = 3; i >= 0; --i ) v = v * 256 + M[p + size_t( i )]; return v; };
    auto set = [&]( size_t p, uint32_t v ) { for ( int i = 0; i < 4; ++i ) { M[p + size_t( i )] = uint8_t( v % 256 ); v /= 256; } };
    for ( int k = 0; k < 256; ++k ) { const size_t q = pc + 1; switch ( c[pc] ) {
        case 0: return St::Halted; case 9: set( w( q ), uint32_t( w( q + 2 ) + 65536 * w( q + 4 ) ) ); pc += 7; break;
        case 10: { uint32_t x = get( w( q + 2 ) ), y = get( w( q + 4 ) ); set( w( q ), x + y ); pc += 7; break; }
        case 11: { uint32_t x = get( w( q + 2 ) ), y = get( w( q + 4 ) ); set( w( q ), x - y ); pc += 7; break; }
        case 12: pc = w( q ); break; case 13: pc = get( w( q ) ) ? pc + 5 : w( q + 2 ); break;
        case 20: { uint8_t x = M[w( q + 2 )]; set( w( q ), x ); pc += 5; break; } default: abort(); } }
    return St::BudgetExceeded; }
static void differential( double budget ) {
    uint64_t n = 0, h = 0; const double t0 = secs();
    while ( secs() - t0 < budget ) { for ( int k = 0; k < 200; ++k ) { Asm a; random_program( a, true ); const size_t z = a.done(); PocketOSVmInstance v; const bool l = v.load( *os, "HELLO", a.b, z ); CHECK( l, "rejected" ); uint8_t M[512] = {}; 
        St s = reference( a, a.entry[0], M ); bool ok = v.start(); CHECK( ok == ( s == St::Halted ) && v.vm().status == s && !memcmp( M, v.vm().memory, 512 ), "init differs" );
        if ( ok ) { s = reference( a, a.entry[1], M ); ok = v.update(); CHECK( ok == ( s == St::Halted ) && !memcmp( M, v.vm().memory, 512 ), "update differs" ); ++h; } ++n; } }
    printf( "DIFFERENTIAL programs %llu (update also run %llu) check failures %u\n", (unsigned long long)n, (unsigned long long)h, failures ); }

static size_t heap() { return mallinfo2().uordblks; }
static void opener( Asm& a, unsigned mode ) { a.k32( 0, 'x' << 8 | mode ); a.call( 41, 0, 2, 128, 5, 504 ); a.halt(); a.entry[1] = a.entry[2] = a.entry[3] = uint16_t( a.pc() - 1 ); }
static void scenarios() {
    os->platform_.contract_backends = &providers; hostile.honest = true;
    auto L = [&]( PocketOSVmInstance& v, Asm& a, const char* app = "HELLO" ) { const size_t n = a.done(); return v.load( *os, app, a.b, n, allow_reg, nullptr, allow_ops, nullptr ); };
    auto result = []( const PocketOSVmInstance& v ) { return int( rd32( v.vm().memory + 504 ) ); };
    { puts( "\nS1 app is switched away while its VM holds a file" ); kit_disk.exists = true; PocketOSVmInstance one, two; Asm a, b; opener( a, 0 ); L( one, a ); printf( "  start one %d, open status %d file-result %d\n", one.start(), result( one ), one.vm().memory[128] );
      b.halt(); os->app_launch( "TIME" ); auto& s = *os->state_; printf( "  now in app %s; one.stop() -> %d; state %d (2=Active)\n", s.apps[s.current_app].id, one.stop(), int( one.state() ) );
      const bool l2 = L( two, b, s.apps[s.current_app].id ); printf( "  second VM in the new app: load %d, start %d\n", l2, two.start() );
      printf( "  reload one -> %d\n", L( one, b ) ); os->app_launch( "HELLO" ); printf( "  back in HELLO: one.stop() -> %d; second VM start -> ", one.stop() ); os->app_launch( "TIME" ); printf( "%d\n", two.start() ); two.stop(); os->app_launch( "HELLO" ); }
    { puts( "\nS2 slowest legal Update: Http.get with 1000 ms timeouts" ); struct Slow : Http { bool get( const char*, void*, uint32_t, uint32_t& n, uint16_t& s, uint32_t t ) override { kit_us += uint64_t( t ) * 1000; n = 0; s = 200; ++k; return true; } unsigned k = 0; } slow; auto p = providers; p.http = &slow; os->platform_.contract_backends = &p;
      Asm a; a.k32( 0, 1000 ); a.k32( 4, 0x70747468 ); a.k32( 8, 0x612f2f3a ); a.halt(); a.entry[2] = a.entry[3] = uint16_t( a.pc() - 1 ); a.here( 1 ); const unsigned top = unsigned( a.pc() ); while ( a.fits( 17 ) ) a.call( 55, 0, 12, 128, 6, 504 ); a.jump( top );
      PocketOSVmInstance v; L( v, a ); v.start(); auto& s = *os->state_; s.apps[s.current_app].permissions |= PocketOSPermissionNetwork; const auto t = kit_us; const bool ok = v.update(); printf( "  one update(): %u blocking calls, %.0f s of virtual time, returned %d status %d\n", slow.k, double( kit_us - t ) / 1e6, ok, int( v.vm().status ) ); os->platform_.contract_backends = &providers; }
    { puts( "\nS3 Filesystem.update on a full medium" ); struct Full final : File { uint32_t s = 0; bool* lost; Result read( void*, uint32_t, uint32_t& n ) override { n = 0; return Result::Ok; } Result write( const void*, uint32_t, uint32_t& n ) override { n = 0; return Result::NoSpace; } Result seek( uint32_t ) override { return Result::Ok; } Result tell( uint32_t& n ) const override { n = 0; return Result::Ok; } Result size( uint32_t& n ) const override { n = 0; return Result::Ok; } Result flush() override { return Result::Ok; } Result close() override { return Result::Ok; } };
      static bool intact = true; auto old = os->platform_.storage_open; os->platform_.storage_open = []( void*, const char*, uint8_t m, void*& h ) -> uint8_t { if ( m == uint8_t( File::Mode::Truncate ) ) intact = false; h = static_cast<File*>( new Full ); return 0; };
      Asm a; a.k32( 0, 'n' << 16 | 'x' << 8 | 1 ); a.call( 43, 0, 3, 128, 1, 504 ); a.halt(); PocketOSVmInstance v; L( v, a ); v.start(); printf( "  status %d, File::Result %d (3=NoSpace), old contents intact: %s\n", result( v ), v.vm().memory[128], intact ? "yes" : "NO" ); os->platform_.storage_open = old; }
    { puts( "\nS4 which event fields can bytecode see?" ); Asm a; a.halt(); a.entry[2] = 1; a.u8( 3 ); a.u16( 0 ); a.halt(); PocketOSVmInstance v; L( v, a ); v.start(); PocketOSAbiEvent e{ sizeof e, 3, 11, 22, 33, 44, 55 }; v.event( e ); unsigned nz = 0; for ( auto c : v.vm().memory ) nz += c != 0; printf( "  after event(type 3, x 11, y 22, dx 33, dy 44, 55 ms) nonzero bytes in memory: %u, x=%u\n", nz, v.vm().memory[0] ); }
    { puts( "\nS5 same tap, tap y via contract Touch.get without a provider (Tab5 today)" ); os->platform_.contract_backends = nullptr; Asm a; a.k32( 0, 1 ); a.call( 85, 0, 4, 128, 16, 504 ); a.halt(); PocketOSVmInstance v; L( v, a ); v.start(); printf( "  Touch.get status %d (-4 = CAPABILITY_MISSING)\n", result( v ) );
      unsigned ok = 0, miss = 0, other = 0; std::string ids; for ( unsigned op = 1; op <= 87; ++op ) { if ( pocketos_contract_operation_privileged( uint16_t( op ) ) ) continue; Asm c; c.call( op, 0, 0, 64, 376, 504 ); c.halt(); PocketOSVmInstance w; L( w, c ); w.start(); const int s = result( w ); if ( s == -4 ) { ++miss; ids += std::to_string( op ) + " "; } else if ( !s ) ++ok; else ++other; } printf( "  79 ops without contract_backends: %u answer CAPABILITY_MISSING (ids %s)\n", miss, ids.c_str() ); os->platform_.contract_backends = &providers; (void)ok; (void)other; }
    { puts( "\nS6 what does a fault tell the owner?" ); Asm a; for ( int i = 0; i < 5; ++i ) a.k32( 0, 1 ); a.reg( 4, 0, "NOPE", "nope" ); a.halt(); PocketOSVmInstance v; L( v, a ); v.start(); printf( "  status %d host_status %d; no program counter, opcode or instruction count is kept\n", int( v.vm().status ), int( v.vm().host_status ) ); }
    { puts( "\nS7 provider re-enters the VM during a call" ); static PocketOSVmInstance* self; static int inner; struct Re : Http { bool get( const char*, void*, uint32_t, uint32_t& n, uint16_t& s, uint32_t ) override { inner = self->update() * 2 + self->stop(); n = 0; s = 200; return true; } } re; auto p = providers; p.http = &re; os->platform_.contract_backends = &p; Asm a; a.k32( 0, 1 ); a.k32( 4, 0x70747468 ); a.k32( 8, 0x612f2f3a ); a.halt(); a.entry[3] = uint16_t( a.pc() - 1 ); a.here( 1 ); a.call( 55, 0, 12, 128, 6, 504 ); a.halt(); PocketOSVmInstance v; self = &v; L( v, a ); v.start(); const bool ok = v.update(); printf( "  outer update %d, call status %d, inner update/stop accepted %d\n", ok, result( v ), inner ); os->platform_.contract_backends = &providers; }
    { puts( "\nS8 HALT-only VM: does an app fault restart or hurt Core?" ); Asm a; a.halt(); a.entry[1] = 1; a.jump( 1 ); PocketOSVmInstance v; L( v, a ); v.start(); const bool u = v.update(); kit_us += 33000; os->loop(); auto& s = *os->state_; printf( "  endless loop update %d status %d (7=budget); Core still runs app %s\n", u, int( v.vm().status ), s.apps[s.current_app].id ); }
    { puts( "\nS9 lifecycle churn: open a file and a socket, never close, 300000 rounds" ); Asm a; a.k32( 0, 'x' << 8 ); a.call( 41, 0, 2, 128, 5, 504 ); a.call( 75, 0, 1, 200, 4, 496 ); a.halt(); const unsigned h = unsigned( a.pc() - 1 ); a.entry[2] = uint16_t( h ); a.entry[3] = uint16_t( h ); a.here( 1 ); a.jump( unsigned( a.pc() ) ); size_t h0 = 0; bool ok = true; unsigned bad = 0;
      for ( int i = 0; i < 300000; ++i ) { if ( i == 1000 ) h0 = heap(); PocketOSVmInstance v; ok &= L( v, a ) && v.start(); bad += result( v ) != 0; if ( i % 3 == 0 ) v.stop(); else if ( i % 3 == 1 ) v.update(); } printf( "  ok %d, failed opens %u, live files %d, live sockets %d, heap growth %lld bytes\n", ok, bad, kit_disk.live, hostile.sockets, (long long)( heap() - h0 ) ); }
    printf( "\nscenario check failures %u\n", failures );
}
static void soak( double budget ) {
    // Full Core loop + a busy VM app + periodic app switches, stop/reload, faults.
    os->platform_.contract_backends = &providers; hostile.honest = true; kit_disk.exists = true;
    Asm r; r.halt(); r.entry[2] = r.entry[3] = 0; r.here( 1 ); r.reg( 4, 0, "POWER", "percent" ); r.reg( 4, 64, "DATETIME", "hhmm" ); r.call( 84, 0, 0, 128, 8, 504 ); r.k32( 200, 'x' << 8 ); r.call( 41, 200, 2, 208, 5, 496 ); r.call( 34, 209, 4, 0, 0, 488 ); r.call( 40, 209, 4, 216, 1, 480 );
    for ( int i = 0; i < 8; ++i ) { r.u8( 16 ); r.u16( 10 + 40 * i ); r.u16( 60 ); r.u16( 32 ); r.u16( 32 ); r.u16( 7 ); r.u8( 1 ); r.u16( 0 ); } while ( r.fits( 14 ) ) r.call( 72, 0, 0, 128, 4, 504 ); r.halt(); const size_t n = r.done();
    unsigned calls = 0; for ( size_t p = 16; p < n; ) { switch ( r.b[p] ) { case 0: ++p; break; case 4: p += 5u + r.b[p + 3] + r.b[p + 4]; ++calls; break; case 0x13: p += 13; ++calls; break; case 16: p += 14; ++calls; break; case 9: p += 7; break; default: abort(); } }
    PocketOSVmInstance v; uint64_t updates = 0, switches = 0, reloads = 0, bad = 0; const double t0 = secs(); double next = t0 + 60; uint64_t last = 0; size_t h0 = 0; std::vector<uint32_t> lat;
    auto go = [&] { return v.load( *os, "HELLO", r.b, n, allow_reg, nullptr, allow_ops, nullptr ) && v.start(); }; bad += !go();
    for ( ;; ) { const auto a = std::chrono::steady_clock::now(); bad += !v.update(); lat.push_back( uint32_t( ( std::chrono::steady_clock::now() - a ).count() ) ); ++updates; if ( rd32( v.vm().memory + 504 ) || rd32( v.vm().memory + 496 ) || rd32( v.vm().memory + 480 ) ) ++bad;
        if ( updates % 64 == 0 ) { kit_us += 33000; os->loop(); }
        if ( updates % 50000 == 0 ) { bad += !v.stop(); os->app_launch( "TIME" ); for ( int i = 0; i < 3; ++i ) { kit_us += 33000; os->loop(); } os->app_launch( "HELLO" ); ++switches; bad += !go(); ++reloads; if ( switches == 20 ) h0 = heap(); }
        if ( updates % 256 == 0 ) { const double t = secs(); if ( t >= next || t - t0 >= budget ) { std::sort( lat.begin(), lat.end() ); printf( "SOAK t=%4.0fs updates %llu host calls %llu (%.2f M/s) p50 %u p99 %u p99.9 %u max %u ns heap %+lld bad %llu\n", t - t0, (unsigned long long)updates, (unsigned long long)( updates * calls ), double( updates - last ) * calls / ( t - next + 60 ) / 1e6, lat[lat.size() / 2], lat[lat.size() * 99 / 100], lat[lat.size() * 999 / 1000], lat.back(), h0 ? (long long)( heap() - h0 - 0 ) : 0LL, (unsigned long long)bad ); fflush( stdout ); lat.clear(); last = updates; next += 60; if ( t - t0 >= budget ) break; } } }
    printf( "SOAK DONE updates %llu switches %llu reloads %llu bad %llu live files %d\n", (unsigned long long)updates, (unsigned long long)switches, (unsigned long long)reloads, (unsigned long long)bad, kit_disk.live );
}
int main( int c, char** a ) {
    const std::string mode = c > 1 ? a[1] : "scenarios"; rs = c > 2 ? strtoull( a[2], nullptr, 10 ) * 0x9e3779b97f4a7c15ULL | 1 : 1; const double t = c > 3 ? atof( a[3] ) : 20;
    providers.accelerometer = &hostile; providers.audio = &hostile; providers.camera = &hostile; providers.clock = &hostile; providers.console = &hostile; providers.filesystem = &hostile; providers.gpio = &hostile; providers.gamepad = &hostile; providers.gyroscope = &hostile; providers.http = &hostile; providers.keyboard = &hostile; providers.light = &hostile; providers.memory = &hostile; providers.microphone = &hostile; providers.mouse = &hostile; providers.socket = &hostile; providers.touch = &hostile; providers.vibration = &hostile;
    os = kit_boot(); if ( mode == "fuzz" ) fuzz( t ); else if ( mode == "diff" ) differential( t ); else if ( mode == "soak" ) soak( t ); else scenarios();
    return failures != 0; }
