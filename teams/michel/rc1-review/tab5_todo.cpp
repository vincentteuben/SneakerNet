// RC1 review: does the TODO app keep a new task on a Tab5?
// Uses the real Core, SILK and TODO app, plus the storage functions copied
// verbatim (by tab5-todo.sh) from src/platform/tab5_native/main/platform.cpp.
// Only FreeRTOS, the SD mount and the mount directory are replaced.
#include "pocketos/internal.h"
#include "pocketos/app_file.h"
#include "platform/tab5_native/tab5_logic.h"
#include <atomic>
#include <cerrno>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <sys/stat.h>
#include <unistd.h>
#include <vector>
#define BSP_SD_MOUNT_POINT RC1_CARD
using SemaphoreHandle_t = void*;
#define pdTRUE 1
#define pdMS_TO_TICKS( x ) ( x )
static int xSemaphoreTake( SemaphoreHandle_t, int ) { return pdTRUE; }
static void xSemaphoreGive( SemaphoreHandle_t ) {}
static struct { SemaphoreHandle_t usb_lock = (void*)1, sd_lock = (void*)1; struct { bool sd = true; } ready;
    std::atomic<int> usb_mib{ 0 }; } b;
constexpr char SDROOT[] = BSP_SD_MOUNT_POINT "/pocketos";
using namespace tab5;
#include "tab5_storage_verbatim.inc"

static std::vector<uint16_t> fb( 720 * 1280 );
static uint32_t now = 1000;
static PocketOSStorageReadResult checked( void*, const char* path, void* out, size_t cap, size_t* n ) {
    // Control: what a complete Tab5 provider would report.
    char full[256];
    if ( !b.ready.sd ) return PocketOSStorageReadResult::Unavailable;
    if ( !storage_path( SDROOT, path, full, sizeof full ) ) return PocketOSStorageReadResult::InvalidArgument;
    if ( access( full, F_OK ) && errno == ENOENT ) return PocketOSStorageReadResult::Missing;
    return storage_read( nullptr, path, out, cap, n ) ? PocketOSStorageReadResult::Ok : PocketOSStorageReadResult::IoError;
}
int main( int argc, char** argv ) {
    // Modes: card-*, nocard, control-* (control adds the missing storage_read_checked).
    const std::string mode = argc > 1 ? argv[1] : "";
    b.ready.sd = mode.find( "nocard" ) == std::string::npos;
    PocketOSPlatform p{};
    p.video_width = 720; p.video_height = 1280;
    p.init = []( void*, PocketOSPlatformState* s ) { s->video_ready = s->touch_ready = true; s->storage_ready = b.ready.sd; return true; };
    p.millis = []( void* ) { return now; };
    p.video_framebuffer = []( void*, size_t* n ) { *n = fb.size(); return fb.data(); };
    p.storage_read = storage_read; p.storage_write = storage_write;
    if ( mode.find( "control" ) != std::string::npos ) p.storage_read_checked = checked;
    PocketOS os( p );
    if ( !os.init() || !os.app_launch( "TODO" ) ) return 2;
    auto* s = pocketos::S( &os );
    s->boot_active = false;
    auto& app = s->apps[s->current_app];
    PocketOSAppContext c( &os, "TODO" );
    size_t n = 0; static uint8_t bytes[65536];
    printf( "%-16s first read=%d", mode.c_str(), int( c.read_file_checked( "apps/todo.dat", bytes, sizeof bytes, n ) ) );
    const auto kb = s->silk.keyboard_bounds( os );
    PocketOSEvent tap{}; tap.type = PocketOSEventType::Tap;
    auto press = [&]( int x, int y ) { tap.x = x; tap.y = y; pocketos::dispatch_shell_event( os, tap ); };
    app.update( c ); press( 360, 1250 ); app.update( c );
    press( 36, kb.y + kb.h * 5 / 12 ); press( 648, kb.y + kb.h * 11 / 12 ); app.update( c );
    

    printf( "  message=\"%s / %s\"", s->silk.view().alert_title, s->silk.view().alert_message );
    struct stat st{};
    const bool there = !stat( RC1_CARD "/pocketos/apps/todo.dat", &st );
    printf( "  file on card=%s (%ld bytes)\n", there ? "YES" : "NO", there ? long( st.st_size ) : 0 );
}
