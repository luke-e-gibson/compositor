#pragma once

#include <wayland-server-core.h>

class Server {
public:
    Server();
    ~Server();

private:
    struct wl_display *wl_display;
	struct wlr_session* session;
	struct wlr_compositor *compositor;
	struct wlr_backend *backend;
	struct wlr_renderer *renderer;
	struct wlr_allocator *allocator;
	struct wlr_scene *scene;
	struct wlr_scene_output_layout *scene_layout;
};
