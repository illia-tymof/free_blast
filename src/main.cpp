#include "layout.h"
#include "tile_colors.h"

#include "graphic_layer.h"
#include <SDL.h>

int main([[maybe_unused]]int argc, [[maybe_unused]]char** argv)
{
    Graphic::imgFlags = IMG_INIT_PNG;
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

        Graphic::Texture tile {};
        tile.load(renderer, "tile.png");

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
                /* test of colors */
                renderer.setColor(0, 0, 0);
                renderer.clear();

                for (std::size_t i {}; i < TileColor::count; ++i)
                {
                    const RgbColor& color { TileColor::colors[i] };
                    tile.setColorMod(color.r, color.g, color.b);
                    renderer.copy(tile, 0, 100 * static_cast<int>(i), 100, 100);
                }
                renderer.present();
            }
        }
    }

    else
    {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Can't init SDL! SDL Error: %s", SDL_GetError());
    }

    Graphic::quit();
    return 0;
}
