#ifndef GAMEUI_HPP
#define GAMEUI_HPP

#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <string>

namespace RunWick {
    class UI {
    private:
        // booleans
        bool bLoadFailed = false ;
        bool bVisible = true ;
        
        // Window Settings
        int wWidth, wHeight ;
        
        // SDL3 Variables
        SDL_Renderer *rnd = nullptr ;
        
        // Textures
        SDL_Texture *textStart = nullptr ;
        SDL_Texture *textSettings = nullptr ;
        SDL_Texture *textCredits = nullptr ;
        SDL_Texture *textExit = nullptr ;
        
        SDL_Texture *btnStart = nullptr ;
        SDL_Texture *btnSettings = nullptr ;
        SDL_Texture *btnCredits = nullptr ;
        SDL_Texture *btnExit = nullptr ;
        
        SDL_Surface *surf = nullptr ;
        
        // Text Strings
        std::string sTextStart = "Start" ;
        std::string sTextSettings = "Settings" ;
        std::string sTextCredits = "Credits" ;
        std::string sTextExit = "Exit" ;
        
        // Colors
        SDL_Color btn_baseColor = {100, 100, 100, 225} ;
        SDL_Color btn_hoverColor = {85, 85, 85, 225} ;
        SDL_Color btn_pressColor = {70, 70, 70, 225} ; ;
        SDL_Color btn_renderColor = btn_baseColor ;
        
        // Locations
        std::string buttonTextureLocation = nullptr ;
        
        // Font
        TTF_Font *font = nullptr ;
        
        // Private functions
    public:
        // Constructor
        UI(SDL_Renderer *rnd = nullptr) ;
        // Destructor
        ~UI() ;
        
        // Getters
        
        // Setters
        UI &setRenderer(SDL_Renderer *&rnd) noexcept ;
        UI &setFont(TTF_Font *&font) noexcept ;
        UI &setVisibility(bool visible) noexcept ;
        UI &setWindowSize(int width, int height) noexcept ;
        
        // Text Setters
        UI &setTextStartString(std::string text) noexcept ;
        UI &setTextSettingsString(std::string text) noexcept ;
        UI &setTextCreditsString(std::string text) noexcept ;
        UI &setTextExitString(std::string text) noexcept ;
        
        UI &setTextSize(int size) noexcept ;
        
        // Button Texture Setters
        UI &setButtonTextureLocation(std::string location) noexcept ;
        // UI &setButtonSettingsTextureLocation(std::string location) noexcept ;
        // UI &setButtonCreditsTextureLocation(std::string location) noexcept ;
        // UI &setButtonExitTextureLocation(std::string location) noexcept ;
        
        
        
        // Functions
        bool init() ;
        void update() ;
    };
}

#endif // GAMEUI_HPP
