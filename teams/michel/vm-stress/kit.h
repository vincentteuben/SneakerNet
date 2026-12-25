// Shared by the host and RV32 benchmarks. No STL, no exceptions.
#pragma once
#include "abi/contract_operations.h"
#include "pocketos/internal.h"
#include "pocketos/console.h"
#include "pocketos/contracts/File.h"
#include "runtime/application_abi.h"
#include "runtime/vm_instance.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifndef KIT_W
#define KIT_W 720
#define KIT_H 1280
#endif
struct Asm { // tiny PVM1 assembler
    uint8_t b[16 + 752]; size_t n = 16; uint16_t mem = 512, entry[4] = {};
    size_t pc() const { return n - 16; }
    bool fits( size_t k ) const { return n + k <= sizeof b - 1; }
    void u8( unsigned v ) { b[n++] = uint8_t( v ); }
    void u16( unsigned v ) { u8( v ); u8( v >> 8 ); }
    void u32( uint32_t v ) { u16( v & 0xffff ); u16( v >> 16 ); }
    void k32( unsigned dst, uint32_t v ) { u8( 9 ); u16( dst ); u32( v ); }
    void add( unsigned d, unsigned a, unsigned c ) { u8( 10 ); u16( d ); u16( a ); u16( c ); }
    void sub( unsigned d, unsigned a, unsigned c ) { u8( 11 ); u16( d ); u16( a ); u16( c ); }
    void jump( unsigned t ) { u8( 12 ); u16( t ); }
    void jz( unsigned a, unsigned t ) { u8( 13 ); u16( a ); u16( t ); }
    void halt() { u8( 0 ); }
    void call( unsigned op, unsigned in, unsigned inn, unsigned out, unsigned cap, unsigned res ) {
        u8( 0x13 ); u16( op ); u16( in ); u16( inn ); u16( out ); u16( cap ); u16( res ); }
    void reg( unsigned opcode, unsigned cell, const char* s, const char* k ) {
        size_t a = strlen( s ), c = strlen( k );
        u8( opcode ); u16( cell ); u8( a ); u8( c );
        while ( *s ) u8( *s++ );
        while ( *k ) u8( *k++ ); }
    void here( int e ) { entry[e] = uint16_t( pc() ); }
    size_t done() {
        const size_t code = n - 16, keep = n; n = 0;
        u8( 'P' ); u8( 'V' ); u8( 'M' ); u8( '1' ); u16( mem ); u16( unsigned( code ) );
        for ( auto e : entry ) u16( e );
        n = keep; return n; }
};
inline uint32_t rd32( const uint8_t* p ) { return p[0] | p[1] << 8 | p[2] << 16 | uint32_t( p[3] ) << 24; }
inline bool allow_ops( void*, uint16_t ) { return true; }
inline bool allow_reg( void*, bool, const char*, size_t, const char*, size_t ) { return true; }

struct RamDisk { uint8_t bytes[4096] = {}; uint32_t size = 0; bool exists = false; int live = 0; };
struct RamFile final : File {
    RamDisk& d; uint32_t c = 0;
    explicit RamFile( RamDisk& x ) : d( x ) { ++d.live; }
    ~RamFile() override { --d.live; }
    Result read( void* p, uint32_t cap, uint32_t& n ) override { n = d.size - c; if ( n > cap ) n = cap; memcpy( p, d.bytes + c, n ); c += n; return Result::Ok; }
    Result write( const void* p, uint32_t s, uint32_t& n ) override { n = 0; if ( s > sizeof d.bytes - c ) return Result::NoSpace; memcpy( d.bytes + c, p, s ); c += s; if ( c > d.size ) d.size = c; n = s; return Result::Ok; }
    Result seek( uint32_t o ) override { if ( o > d.size ) return Result::InvalidArgument; c = o; return Result::Ok; }
    Result tell( uint32_t& o ) const override { o = c; return Result::Ok; }
    Result size( uint32_t& s ) const override { s = d.size; return Result::Ok; }
    Result flush() override { return Result::Ok; }
    Result close() override { return Result::Ok; }
};
inline uint16_t kit_fb[size_t( KIT_W ) * KIT_H];
inline RamDisk kit_disk;
inline uint64_t kit_us = 0; // virtual clock: provider cost is not part of the measurement
inline PocketOSPlatform kit_platform() {
    PocketOSPlatform p{};
    p.video_width = KIT_W; p.video_height = KIT_H;
    p.video_framebuffer = []( void*, size_t* c ) { *c = size_t( KIT_W ) * KIT_H; return kit_fb; };
    p.video_blit_rgb565 = []( void*, int, int, int, int, const uint16_t*, int ) {};
    p.audio_volume = []( void*, int ) {};
    p.init = []( void*, PocketOSPlatformState* s ) { s->video_ready = s->audio_ready = s->storage_ready = true; return true; };
    p.update = []( void*, PocketOSPlatformState* s ) { s->power_ready = true; s->battery_percent = 80; s->battery_mv = 3900; s->imu_ready = true; s->accel_z = 1; };
    p.millis = []( void* ) { return uint32_t( kit_us / 1000 ); };
    p.micros = []( void* ) { return uint32_t( kit_us ); };
    p.monotonic_micros = []( void* ) { return kit_us; };
    p.storage_open = []( void*, const char*, uint8_t mode, void*& h ) -> uint8_t {
        h = nullptr; const auto m = File::Mode( mode );
        if ( ( m == File::Mode::Read || m == File::Mode::ReadWrite ) && !kit_disk.exists ) return uint8_t( File::Result::NotFound );
        if ( m == File::Mode::CreateNew && kit_disk.exists ) return uint8_t( File::Result::AlreadyExists );
        if ( m == File::Mode::CreateNew || m == File::Mode::Truncate ) { kit_disk.exists = true; kit_disk.size = 0; }
        h = static_cast<File*>( new RamFile( kit_disk ) ); return 0; };
    return p;
}
inline PocketOS* kit_boot() {
    alignas( PocketOS ) static unsigned char room[sizeof( PocketOS )];
    auto* os = new ( room ) PocketOS( kit_platform() );
    if ( !os->init() ) { puts( "FATAL init" ); exit( 2 ); }
    os->set_animations_enabled( false );
    for ( int i = 0; i < 200; ++i ) { kit_us += 33000; os->loop(); }
    os->app_launch( "HELLO" );
    for ( int i = 0; i < 100; ++i ) { kit_us += 33000; os->loop(); }
    os->app_launch( "HELLO" );
    auto* s = os->state_;
    if ( strcmp( s->apps[s->current_app].id, "HELLO" ) ) { puts( "FATAL app" ); exit( 2 ); }
    s->apps[s->current_app].permissions = PocketOSPermissionNetwork | PocketOSPermissionPeripherals | PocketOSPermissionStorageRead | PocketOSPermissionStorageWrite;
    return os;
}
