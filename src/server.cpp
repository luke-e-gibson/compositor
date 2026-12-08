#include "server.h"

#include <assert.h>
#include <cstdlib>
#include <getopt.h>
#include <stdbool.h>
#include <stdexcept>
#include <stdlib.h>
#include <stdio.h>
#include <sys/types.h>
#include <time.h>
#include <unistd.h>
#include <wayland-server-core.h>
#include <wayland-server-protocol.h>
#include <wlr/backend.h>
#include <wlr/render/allocator.h>
#include <wlr/render/wlr_renderer.h>
#include <wlr/types/wlr_cursor.h>
#include <wlr/types/wlr_compositor.h>
#include <wlr/types/wlr_data_device.h>
#include <wlr/types/wlr_input_device.h>
#include <wlr/types/wlr_keyboard.h>
#include <wlr/types/wlr_output.h>
#include <wlr/types/wlr_output_layout.h>
#include <wlr/types/wlr_pointer.h>
#include <wlr/types/wlr_scene.h>
#include <wlr/types/wlr_seat.h>
#include <wlr/types/wlr_subcompositor.h>
#include <wlr/types/wlr_xcursor_manager.h>
#include <wlr/types/wlr_xdg_shell.h>
#include <wlr/types/wlr_fractional_scale_v1.h>
#include <wlr/types/wlr_session_lock_v1.h>
#include <wlr/types/wlr_viewporter.h>
#include <wlr/util/log.h>
#include <xkbcommon/xkbcommon-keysyms.h>
#include <xkbcommon/xkbcommon.h>
#include <unistd.h>
#include <drm_fourcc.h>
#include <sys/wait.h>
#include <drm_fourcc.h>
#include <wlr/render/allocator.h>
#include <wlr/render/wlr_renderer.h>
#include <wlr/types/wlr_layer_shell_v1.h>
#include <wlr/xwayland.h>
#include <drm_fourcc.h>
#include <wlr/types/wlr_buffer.h>
#include <wlr/backend/session.h>

Server::Server() {
    wlr_log_init(WLR_DEBUG, nullptr);

    this->wl_display = wl_display_create();
    this->backend = wlr_backend_autocreate(wl_display_get_event_loop(this->wl_display), &this->session);
    if(this->backend == nullptr) {
        wlr_log(WLR_ERROR, "failed to create wlr_backend");
        throw new std::runtime_error("failed to create wlr_backend");
    }

    this->renderer = wlr_renderer_autocreate(this->backend);
    if(this->renderer == nullptr) {
        wlr_log(WLR_ERROR, "failed to create wlr_renderer");
        throw new std::runtime_error("failed to create wlr_renderer");
    }
    wlr_renderer_init_wl_display(this->renderer, this->wl_display);

    this->allocator = wlr_allocator_autocreate(this->backend, this->renderer);
    if(this->allocator) {
        wlr_log(WLR_ERROR, "failed to create wlr_allocator");
        throw new std::runtime_error("failed to create wlr_allocator");
    }

    this->compositor = wlr_compositor_create(this->wl_display, 5, this->renderer);
    wlr_subcompositor_create(this->wl_display);
    wlr_data_device_manager_create(this->wl_display);

    wlr_fractional_scale_manager_v1_create(this->wl_display, 1);
    wlr_viewporter_create(this->wl_display);

}

Server::~Server() {

}
