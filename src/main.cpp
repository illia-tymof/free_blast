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

        int rendererW {};
        int rendererH {};
        if (SDL_GetRendererOutputSize(renderer.getRenderer(), &rendererW, &rendererH) != 0)
        {
            SDL_LogError(SDL_LOG_CATEGORY_VIDEO, "Can't get renderer output size. SDL Error: %s", SDL_GetError());
            rendererW = 720;
            rendererH = 1280;
        }

        Graphic::Viewport windowView {};
        windowView.set(0, 0, rendererW, rendererH);
        Graphic::Viewport gridView {};
        gridView.set(200, 200, 250, 250);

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

                if (event.type == SDL_WINDOWEVENT && event.window.type == SDL_WINDOWEVENT_SIZE_CHANGED)
                {
                    if (SDL_GetRendererOutputSize(renderer.getRenderer(), &rendererW, &rendererH) != 0)
                    {
                        SDL_LogError(SDL_LOG_CATEGORY_VIDEO, "Can't get renderer output size. SDL Error: %s", SDL_GetError());
                        rendererW = 720;
                        rendererH = 1280;
                    }
                }
            }

            if (window.isShown())
            {
                /* don't give the fuck to it I tried to test viewports */
                renderer.setViewport(windowView);
                renderer.setColor(0, 0, 0);
                renderer.clear();
                SDL_Rect rect1 { 0, 0, 100, 100};
                renderer.setColor(255, 0, 0);
                SDL_RenderFillRect(renderer.getRenderer(), &rect1);
                renderer.setViewport(gridView);
                renderer.setColor(0, 255, 0);
                SDL_RenderFillRect(renderer.getRenderer(), &rect1);
                renderer.setViewport(windowView);
                rect1.x = 300;
                rect1.y = 300;
                renderer.setColor(0, 0, 255);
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
