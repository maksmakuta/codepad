#ifndef CODEPAD_APP
#define CODEPAD_APP

#include <SDL3/SDL_events.h>

namespace codepad {

    class App final {
    public:
        App();
        ~App();

        void onInit(int, const char**);
        void onDestroy();

        void onUpdate(float);
        void onDraw();
        void onEvent(const SDL_Event&);
    };    
    
}

#endif
