#ifndef CREDITSUI_HPP
#define CREDITSUI_HPP

#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <string>

namespace RW {
    struct WindowSize {
        float x, y, w, h ;
        WindowSize(float x = 0, float y =0 , float width = 1000, float height = 600) : x(x), y(y), w(width), h(height) {}
    };
    
    // Text Handler struct for managing text variables(path, text, texture)
    struct TextHandler {
        // Implementation Idiom
        struct impl ;
        impl *pImpl = nullptr ;
        
        SDL_FRect wSize ;
        bool bInitFailed = false ;
        
        // Constructor
        TextHandler() ;
        
        // Destructor
        ~TextHandler() ;
        
        // Functions
        TextHandler &centerX() noexcept ;
        TextHandler &centerY() noexcept ;
        TextHandler &loadText(TTF_Font *font, SDL_Surface *&surf, SDL_Renderer *&rnd) noexcept ;
    };
    
    // Button Handler struct for managing variables related to it
    struct ButtonHandler {
        // Implementation Idiom
        struct impl ;
        impl *pImpl = nullptr ;
        
        SDL_FRect wSize ;
        bool bInitFailed = false ;
        
        // Constructor
        ButtonHandler() ;
        // Destructor
        ~ButtonHandler() ;
        
        
        // Setters
        ButtonHandler &centerX() noexcept ;
        ButtonHandler &setY(const float y) noexcept ;
        ButtonHandler &setButtonSize(const float width, const float height) noexcept ;
        ButtonHandler &setTexture(SDL_Texture *texture) noexcept ;
        ButtonHandler &loadText(TTF_Font *font, SDL_Surface *&surf, SDL_Renderer *&rnd) noexcept ;
        
        // Getters
        
        // Functions
        bool onMouse(const SDL_MouseButtonEvent *eMouse) const noexcept ;
    };
    
    class CreditsUI {
    private:
        // Booleans
        bool bExitRequest = false ;
        bool bInitFailed = false ;
        
        // SDL3 Variables
        SDL_Renderer *rnd = nullptr ;
        SDL_Event *evn = nullptr ;
        SDL_MouseButtonEvent *eMouse = nullptr ;
        SDL_Surface *surf = nullptr ;
        
        // Texts
        TextHandler projectCredits ;
        TextHandler sfxCredits ;
        TextHandler musicCredits ;
        TextHandler backgroundCredits ;
        TextHandler characterKnightCredits ;
        TextHandler characterEnemyCredits ;
        TextHandler fontArimoCredits ;
        TextHandler fontKaushanCredits ;
        TextHandler logoCredits ;
        TextHandler UICredits ;
        
        // Buttons
        ButtonHandler btnBack ;
        SDL_Texture *btnBaseTexture = nullptr ;
        SDL_Texture *btnHoverTexture = nullptr ;
        SDL_Texture *btnPressTexture = nullptr ;
        
        // Background
        SDL_Texture *bgTexture = nullptr ;
        
        
        // Font
        TTF_Font *font = nullptr ;
        
        // Sizes
        int nFontSize = 20 ;
        int nGapSize = 40 ;
        WindowSize wndSize ;
        SDL_FRect bgRect {0, 0, 0, 0} ;
        
        // Private Functions
        bool initVars() ;
        bool initText() ;
        bool initButton() ;
        void initSize() ;
    public:
        // Constructor
        CreditsUI() ;
        
        // Destructor
        ~CreditsUI() ;
        
        // Setters
        CreditsUI &setRenderer(SDL_Renderer *rnd) noexcept ;
        CreditsUI &setEventHandler(SDL_Event *evn) noexcept ;
        CreditsUI &exitReset() noexcept ;
        CreditsUI &setWindowSize(WindowSize wndSize) noexcept ;
        
        // font
        CreditsUI &setFont(TTF_Font *font) noexcept ;
        CreditsUI &setFontSize(const int size) noexcept ;
        
        // Text
        CreditsUI &setprojectCreditsText(std::string text) ;
        CreditsUI &setsfxCreditsText(std::string text) ;
        CreditsUI &setmusicCreditsText(std::string text) ;
        CreditsUI &setbackgroundCreditsText(std::string text) ;
        CreditsUI &setcharacterKnightCreditsText(std::string text) ;
        CreditsUI &setcharacterEnemyCreditsText(std::string text) ;
        CreditsUI &setfontArimoCreditsText(std::string text) ;
        CreditsUI &setfontKaushanCreditsText(std::string text) ;
        CreditsUI &setlogoCreditsText(std::string text) ;
        CreditsUI &setUICreditsText(std::string text) ;
        
        // Button
        CreditsUI &setBaseTexture(SDL_Texture *texture) noexcept ;
        CreditsUI &setHoverTexture(SDL_Texture *texture) noexcept ;
        CreditsUI &setPressTexture(SDL_Texture *texture) noexcept ;
        
        // Background Texture
        CreditsUI &setBgTexture(SDL_Texture *texture) noexcept ;
        CreditsUI &setBgSize(int width, int height) noexcept ;
        
        
        // Getters
        bool exitRequest() const noexcept ;
        
        
        // Functions
        bool init() ;
        void update() ;
        void render() ;
    };
}

#endif // CREDITSUI_HPP