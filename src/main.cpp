#include <SDL.h>
#include <SDL_log.h>
#include <fstream>
#include <string>

static bool leerTodoDesbloqueado(const char* ruta) {
    std::ifstream archivo(ruta);
    if (!archivo.is_open()) {
        return true; // Valor por defecto si aún no se carga el archivo
    }
    std::string contenido((std::istreambuf_iterator<char>(archivo)),
                           std::istreambuf_iterator<char>());
    return contenido.find("\"todo_desbloqueado\": true") != std::string::npos ||
           contenido.find("\"todo_desbloqueado\":true") != std::string::npos;
}

int main(int argc, char* argv[]) {
    (void)argc;
    (void)argv;

    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO | SDL_INIT_EVENTS) != 0) {
        SDL_Log("Error al iniciar SDL2: %s", SDL_GetError());
        return 1;
    }

    bool todoDesbloqueado = leerTodoDesbloqueado("assets/unlock_all.json");
    SDL_Log("MJ-The-Ultimate-Experience- iniciado | Todo desbloqueado: %s",
            todoDesbloqueado ? "SI" : "NO");

    SDL_Window* ventana = SDL_CreateWindow(
        "MJ: The Experience (SDL2)",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        800,
        480,
        SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE
    );

    if (!ventana) {
        SDL_Log("Error al crear ventana: %s", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    SDL_Renderer* renderer = SDL_CreateRenderer(ventana, -1, SDL_RENDERER_ACCELERATED);
    bool corriendo = true;
    SDL_Event evento;

    while (corriendo) {
        while (SDL_PollEvent(&evento)) {
            if (evento.type == SDL_QUIT) {
                corriendo = false;
            }
        }

        // Fondo oscuro base para comprobar que el bucle gráfico corre limpio
        SDL_SetRenderDrawColor(renderer, 12, 18, 36, 255);
        SDL_RenderClear(renderer);
        SDL_RenderPresent(renderer);
        SDL_Delay(16);
    }

    if (renderer) SDL_DestroyRenderer(renderer);
    if (ventana) SDL_DestroyWindow(ventana);
    SDL_Quit();
    return 0;
}
