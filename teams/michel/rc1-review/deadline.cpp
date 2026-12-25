// Deadline scenarios on the frozen candidate. argv: virtual | real SECONDS
#include "kit.h"
#include "pocketos/contract_backends.h"
#include "pocketos/contracts/Http.h"
#include <chrono>
#include <vector>
#include <algorithm>
static PocketOS* os; static unsigned slow_us = 0;
struct SlowFile final : File {
    RamFile f{ kit_disk };
    Result read( void* p, uint32_t c, uint32_t& n ) override { return f.read( p, c, n ); }
    Result write( const void* p, uint32_t s, uint32_t& n ) override { kit_us += slow_us; return f.write( p, s, n ); }
    Result seek( uint32_t o ) override { return f.seek( o ); }
    Result tell( uint32_t& o ) const override { return f.tell( o ); }
    Result size( uint32_t& s ) const override { return f.size( s ); }
    Result flush() override { return Result::Ok; }
    Result close() override { return Result::Ok; }
};
static size_t writer( Asm& a ) { // Update: open Truncate, write 4 bytes, close, HALT
    a.halt(); a.entry[2] = a.entry[3] = 0; a.here( 1 );
    a.k32( 0, 'x' << 8 | unsigned( File::Mode::Truncate ) ); a.call( 41, 0, 2, 128, 5, 504 );
    for ( int i = 0; i < 4; ++i ) { a.u8( 20 ); a.u16( 200 ); a.u16( 129 + i ); a.k32( 300, 0 ); a.add( 240 + 0, 200, 300 ); }
    a.halt(); return a.done(); }
static void virt() {
    for ( unsigned us : { 1000u, 3900u, 4000u, 5000u, 20000u } ) {
        slow_us = us; kit_disk = {};
        os->platform_.storage_open = []( void*, const char*, uint8_t mode, void*& h ) -> uint8_t { if ( File::Mode( mode ) == File::Mode::Truncate ) { kit_disk.exists = true; kit_disk.size = 0; } h = static_cast<File*>( new SlowFile ); return 0; };
        // Filesystem.create = whole-file write (open + write + close) in one operation
        Asm a; a.halt(); a.entry[2] = a.entry[3] = 0; a.here( 1 );
        a.k32( 0, 0x00007801 ); a.k32( 4, 0x64636261 ); // len=1,'x',0,0,"abcd"
        a.call( 42, 0, 8, 128, 8, 504 ); a.halt();
        const size_t n = a.done(); PocketOSVmInstance v;
        const bool l = v.load( *os, "HELLO", a.b, n, allow_reg, nullptr, allow_ops, nullptr ), s = v.start(), u = v.update();
        printf( "write takes %5u us: load %d start %d update %d vm-status %d (10=time) abi %d elapsed %u us pc %u op %u; bytes on disk %u; next update %d\n", us, l, s, u, int( v.vm().status ), int( rd32( v.vm().memory + 504 ) ), v.vm().elapsed_us, v.vm().last_pc, v.vm().last_opcode, kit_disk.size, v.update() );
    }
    struct Slow : Http { unsigned given = 0, k = 0; bool get( const char*, void*, uint32_t, uint32_t& n, uint16_t& s, uint32_t t ) override { given = t; ++k; kit_us += 30000; n = 0; s = 200; return true; } } slow;
    PocketOSContractBackends p{}; p.http = &slow; os->platform_.contract_backends = &p;
    Asm a; a.k32( 0, 1000 ); a.k32( 4, 0x70747468 ); a.k32( 8, 0x612f2f3a ); a.halt(); a.entry[2] = a.entry[3] = uint16_t( a.pc() - 1 ); a.here( 1 ); a.call( 55, 0, 12, 128, 6, 504 ); a.halt();
    PocketOSVmInstance v; const size_t n = a.done(); v.load( *os, "HELLO", a.b, n, allow_reg, nullptr, allow_ops, nullptr ); v.start(); const bool u = v.update();
    printf( "Http.get asks 1000 ms, provider is given %u ms and answers after 30 ms: update %d status %d, next %d\n", slow.given, u, int( v.vm().status ), v.update() );
}
static uint64_t now() { return uint64_t( std::chrono::duration_cast<std::chrono::nanoseconds>( std::chrono::steady_clock::now().time_since_epoch() ).count() ); }
static void real( double secs ) {
    os->platform_.monotonic_micros = []( void* ) { return now() / 1000; };
    Asm r; r.halt(); r.entry[2] = r.entry[3] = 0; r.here( 1 ); r.reg( 4, 0, "POWER", "percent" ); r.reg( 4, 64, "DATETIME", "hhmm" ); r.call( 84, 0, 0, 128, 8, 504 );
    for ( int i = 0; i < 8; ++i ) { r.u8( 16 ); r.u16( 10 + 40 * i ); r.u16( 60 ); r.u16( 32 ); r.u16( 32 ); r.u16( 7 ); r.u8( 1 ); r.u16( 0 ); } for ( int i = 0; i < 20; ++i ) r.add( 200, 200, 204 ); r.halt(); const size_t n = r.done();
    PocketOSVmInstance v; auto go = [&] { return v.load( *os, "HELLO", r.b, n, allow_reg, nullptr, allow_ops, nullptr ) && v.start(); }; if ( !go() ) { puts( "FATAL" ); return; }
    std::vector<uint32_t> lat; uint64_t t0 = now(), ups = 0, faults = 0, other = 0;
    while ( now() - t0 < uint64_t( secs * 1e9 ) ) { const uint64_t a = now(); const bool ok = v.update(); lat.push_back( uint32_t( now() - a ) ); ++ups; if ( !ok ) { if ( v.vm().status == PocketOSVmStatus::TimeBudgetExceeded ) ++faults; else ++other; while ( !go() ) {} } }
    std::sort( lat.begin(), lat.end() ); auto q = [&]( double f ) { return lat[size_t( double( lat.size() - 1 ) * f )] / 1000.0; };
    printf( "real clock %.0f s: %llu updates, us p50 %.2f p95 %.2f p99 %.2f p99.9 %.2f max %.1f; time-budget faults %llu (1 per %.0f) other %llu\n", secs, (unsigned long long)ups, q( .5 ), q( .95 ), q( .99 ), q( .999 ), q( 1 ), (unsigned long long)faults, faults ? double( ups ) / faults : 0.0, (unsigned long long)other );
}
int main( int c, char** a ) { os = kit_boot(); if ( c > 1 && !strcmp( a[1], "real" ) ) real( atof( a[2] ) ); else virt(); }
