#include "layout.h"

#include "graphic_layer.h"
#include <SDL.h>

int main([[maybe_unused]]int argc, [[maybe_unused]]char** argv)
{
    Graphic::imgFlags = 0;
    Graphic::mixerFlags = 0;

    if (Graphic::init(Graphic::Init::init_sdl))
    {
        SDL_Log("started");

        Graphic::Window window {};
        window.create("Free Blast!", 720, 1280, SDL_WINDOW_SHOWN | SDL_WINDOW_FULLSCREEN);

        Graphic::Renderer renderer {};
        renderer.create(window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);

        Layout layout {};
        layout.updateScreenSize(renderer);
        layout.setGuiScale(1.0f);
        layout.updateElements();

        bool rendererOnPause { false };
        SDL_Event event {};
        bool running { true };
        while (running)
        {
            while (SDL_PollEvent(&event))
            {
                if (event.type == SDL_QUIT)
                    running = false;

                window.handleEvents(event);

                if (window.isClosed())
                    running = false;

                if (event.type == SDL_WINDOWEVENT && event.window.event == SDL_WINDOWEVENT_SIZE_CHANGED)
                {
                    layout.updateScreenSize(renderer);
                    layout.updateElements();
                }

                if (event.type == SDL_APP_WILLENTERBACKGROUND)
                    rendererOnPause = true;
                else if (event.type == SDL_APP_DIDENTERFOREGROUND)
                    rendererOnPause = false;
            }

            if (!rendererOnPause && window.isShown())
            {
                /* don't give the fuck to it either, I tested layout */
                SDL_Log("Rendered");
                const auto& el { layout.getElements() };
                renderer.setColor(0, 0, 0);
                renderer.clear();
                SDL_Rect rect1 { static_cast<int>(el[0].x),
                                 static_cast<int>(el[0].y),
                                 static_cast<int>(el[0].w),
                                 static_cast<int>(el[0].h) };
                SDL_Log("%d %d %d %d", rect1.x, rect1.y, rect1.w, rect1.h);
                renderer.setColor(255, 0, 0);
                SDL_RenderFillRect(renderer.getRenderer(), &rect1);
                renderer.present();
            }
        }
    }

    else
    {
        SDL_Log("Cant start sdl error %s", SDL_GetError());
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Can't init SDL! SDL Error: %s", SDL_GetError());
    }

    Graphic::quit();
    return 0;
}
