#include <epoxy/gl.h>
#include <SDL3/SDL.h>
#include <glm/glm.hpp>

#include <print>

#include "codepad/App.hpp"

int main(const int argc, const char** argv){
    auto app = codepad::App();

    if (!SDL_Init(SDL_INIT_VIDEO)) {
        std::println("SDL_Init failed: {}", SDL_GetError());
        return 1;
    }

    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
    SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);

    SDL_Window* window = SDL_CreateWindow(
        "Codepad",
        800,
        600,
        SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE
    );
    if (!window) {
        std::println("SDL_CreateWindow failed: {}", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    SDL_GLContext gl_context = SDL_GL_CreateContext(window);
    if (!gl_context) {
        std::println("SDL_GL_CreateContext failed: {}", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    SDL_GL_MakeCurrent(window, gl_context);
    SDL_GL_SetSwapInterval(1);

    app.onInit(argc,argv);

    Uint64 last_counter = SDL_GetPerformanceCounter();
    const double freq = static_cast<double>(SDL_GetPerformanceFrequency());

    bool running = true;
    while (running) {
        const Uint64 now = SDL_GetPerformanceCounter();
        const float dt = static_cast<float>(static_cast<double>(now - last_counter) / freq);
        last_counter = now;

        app.onUpdate(dt);

        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            app.onEvent(event);
            if (event.type == SDL_EVENT_QUIT) {
                running = false;
            }
        }

        int fb_w = 0;
        int fb_h = 0;
        SDL_GetWindowSizeInPixels(window, &fb_w, &fb_h);
        fb_h = std::max(fb_h, 1);

        glViewport(0, 0, fb_w, fb_h);
        glClearColor(0.10f, 0.12f, 0.16f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        app.onDraw();
        SDL_GL_SwapWindow(window);
    }

    app.onDestroy();

    SDL_GL_DestroyContext(gl_context);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
