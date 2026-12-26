#include "CreditsUI.hpp"
#include "CreditsUI.hpp"


using namespace RW ;
using CUI = CreditsUI ;

// Text Handler struct
struct TextHandler::impl {
    SDL_FRect rect = {0, 0, 0, 0} ;
    SDL_Color color = {255, 255, 255, 255} ;
    SDL_Texture *texture = nullptr ;
    std::string text ;
    
    impl() {} ;
    ~impl() {
        if (texture) {
            SDL_DestroyTexture(texture) ;
            texture = nullptr ;
        }
    };
};

// Constructor
TextHandler::TextHandler() : pImpl(new (std::nothrow) impl) {
    if (!pImpl) {
        SDL_Log("Failed to create Implementation in TextHandler [%s]\n", __FUNCTION__) ;
        bInitFailed = true ;
        return ;
    }
}

// Destructor
TextHandler::~TextHandler() {
    if (pImpl) {
        delete pImpl ;
        pImpl = nullptr ;
    }
}

TextHandler &TextHandler::centerX() noexcept {
    if (bInitFailed) [[unlikely]] {
        return *this ;
    }
    
    if (!pImpl->texture) {
        SDL_Log("Call loadText(...) before center alignment") ;
        return *this ;
    }
    
    pImpl->rect.x = wSize.x + (wSize.w - pImpl->rect.w) / 2.f ;
    
    return *this ;
}

TextHandler &TextHandler::loadText(TTF_Font *font, SDL_Surface *&surf, SDL_Renderer *&rnd) noexcept {
    if (bInitFailed) [[unlikely]] {
        return *this ;
    }
    
    if (rnd) {
        SDL_Log("Provided renderer is null [%s]\n", __FUNCTION__) ;
        bInitFailed = true ;
        return *this ;
    }
    
    if (!font) {
        SDL_Log("Provided Font is null [%s]\n", __FUNCTION__) ;
        bInitFailed = true ;
        return *this ;
    }
    
    if (surf) {
        SDL_DestroySurface(surf) ;
        surf = nullptr ;
    }
    
    surf = TTF_RenderText_Blended(font, pImpl->text.c_str(), pImpl->text.length(), pImpl->color) ;
    if (!surf) {
        SDL_Log("Failed to create text [%s]: %s\n", __FUNCTION__, SDL_GetError()) ;
        bInitFailed = true ;
        return *this ;
    }
    
    // Size set
    pImpl->rect.w = surf->w ;
    pImpl->rect.h = surf->h ;
    
    
    if (pImpl->texture) {
        SDL_DestroyTexture(pImpl->texture) ;
        pImpl->texture = nullptr ;
    }
    
    // Surface to texture
    pImpl->texture = SDL_CreateTextureFromSurface(rnd, surf) ;
    if (!pImpl->texture) {
        SDL_Log("Failed to load texture from srface [%s]: %s\n", __FUNCTION__, SDL_GetError()) ;
        bInitFailed = true ;
        return *this ;
    }
    
    // Cleanuo
    SDL_DestroySurface(surf) ;
    surf = nullptr ;
    
    return *this ;
}

// Button Handler struct
ButtonHandler::ButtonHandler() {}
// Private Functions

bool CUI::initVars() {
    return true ;
}

bool CUI::initText() {
    return true ;
}


// Constructor

CUI::CreditsUI() {}

// Destructor

CUI::~CreditsUI() {}


// Setters

CUI &CUI::setRenderer(SDL_Renderer *rnd) noexcept {
    if (!rnd) {
        SDL_Log("Provided renderer is null [%s]\n", __FUNCTION__) ;
        return *this ;
    }
    
    this->rnd = rnd ;
    return *this ;
}

CUI &CUI::setEventHandler(SDL_Event *evn) noexcept {
    if (!evn) {
        SDL_Log("Provided event handler is null [%s]\n", __FUNCTION__) ;
        return *this ;
    }
    
    this->evn = evn ;
    return *this ;
}

CUI &CUI::exitReset() noexcept {
    
    return *this ;
}

CUI &CUI::setWindowSize(const int w, const int h) noexcept {
    
    return *this ;
}


// font

CUI &CUI::setFont(TTF_Font *font) noexcept {
    
    return *this ;
}

CUI &CUI::setFontSize(const int size) noexcept {
    
    return *this ;
}


// Text

CUI &CUI::setprojectCreditsText(std::string text) {
    
    return *this ;
}

CUI &CUI::setsfxCreditsText(std::string text) {
    
    return *this ;
}

CUI &CUI::setmusicCreditsText(std::string text) {
    
    return *this ;
}

CUI &CUI::setbackgroundCreditsText(std::string text) {
    
    return *this ;
}

CUI &CUI::setcharacterKnightCreditsText(std::string text) {
    
    return *this ;
}

CUI &CUI::setcharacterEnemyCreditsText(std::string text) {
    
    return *this ;
}

CUI &CUI::setfontArimoCreditsText(std::string text) {
    
    return *this ;
}

CUI &CUI::setfontKaushanCreditsText(std::string text) {
    
    return *this ;
}

CUI &CUI::setlogoCreditsText(std::string text) {
    
    return *this ;
}

CUI &CUI::setUICreditsText(std::string text) {
    
    return *this ;
}


// Getters

bool CUI::exitRequested() const noexcept {
    
}

// Functions

bool CUI::init() {
    if (!initVars()) {
        return false ;
    }
    
    return true ;
}

void CUI::update() {
    
}

void CUI::render() {
    
}