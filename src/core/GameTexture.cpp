#include "GameTexture.hpp"
#include <SDL3_image/SDL_image.h>
#include <utility>
#include <cmath>

using namespace RW ;


// Enemy Class
// Private Functions
void Enemy::animate(float dt) {
    for (auto &enemy : enemies) {
        enemy.fTimer += dt ;
        
        if (enemy.fTimer >= FRAME_TIME) {
            enemy.fTimer -= FRAME_TIME ;
            enemy.xSource = W_FRAME * (enemy.nFrame % enemy.nTotalFrame) ;
            
            enemy.nFrame = (enemy.nFrame + 1) % enemy.nTotalFrame ;
        }
    }
}

void Enemy::checkCollision(const SDL_FRect &playerRect) {
    for (auto &enemy : enemies) {
        SDL_FRect enemyRCollide = {enemy.x, enemy.y, (float) W_FRAME * 1.5f, (float) H_FRAME * 1.5f} ;
        enemyRCollide.x += ((W_FRAME / 2.f) * 1.5f) - 27.f ;
        enemyRCollide.w -= ((H_FRAME / 2.f) * 2.f) + 22.f ;
        enemyRCollide.y += ((W_FRAME / 2.f) * 1.5f) - 20.f ;
        enemyRCollide.h -= ((H_FRAME / 2.f) * 2.f) + 26.f ;
        if (playerRect.x < enemyRCollide.x + enemyRCollide.w &&
            playerRect.x + playerRect.w > enemyRCollide.x &&
            playerRect.y < enemyRCollide.y + enemyRCollide.h &&
            playerRect.y + playerRect.h > enemyRCollide.y
        ) [[unlikely]] {
            bCollided = true ;
            return ;
        }
    }
}

bool Enemy::initTextures() {
    if (!rnd) {
        SDL_Log("Null Renderer, Can't load Textures: [%s]\n", __FUNCTION__) ;
        return false ;
    }
    
    enemySkyTex = IMG_LoadTexture(rnd, enemySkyTexLocation.c_str()) ;
    if (!enemySkyTex) {
        SDL_Log("Failed to load Enemy Sky Texture [%s]: %s\n", __FUNCTION__, SDL_GetError()) ;
        return false ;
    }
    
    enemyGroundTex = IMG_LoadTexture(rnd, enemyGroundTexLocation.c_str()) ;
    if (!enemyGroundTex) {
        SDL_Log("Failed to load Enemy Ground Texture [%s]: %s\n", __FUNCTION__, SDL_GetError()) ;
        return false ;
    }
    
    return true ;
}


// Constructor
Enemy::Enemy(SDL_Renderer *rnd, std::string enemySkyLocation, std::string enemyGroundLocation)
    : rnd(rnd), enemySkyTexLocation(std::move(enemySkyLocation)), enemyGroundTexLocation(std::move(enemyGroundLocation)) {
}

// Destructor
Enemy::~Enemy() {
    if (enemySkyTex) {
        SDL_DestroyTexture(enemySkyTex) ;
        enemySkyTex = nullptr ;
    }
    
    if (enemyGroundTex) {
        SDL_DestroyTexture(enemyGroundTex) ;
        enemyGroundTex = nullptr ;
    }
    
}


// Setters
Enemy &Enemy::setEnemySkyTexLocation(std::string location) {
    if (!location.empty()) {
        enemySkyTexLocation = location ;
    } else {
        SDL_Log("Provided location is empty %s\n", __FUNCTION__) ;
    }
    return *this ;
}

Enemy &Enemy::setEnemyGroundTexLocation(std::string location) {
    if (!location.empty()) {
        enemyGroundTexLocation = location ;
    } else {
        SDL_Log("Provided location is empty %s\n", __FUNCTION__) ;
    }
    return *this ;
}

Enemy &Enemy::setRenderer(SDL_Renderer *&rnd) {
    if (!rnd) {
        SDL_Log("No Renderer Detected, nullptr renderer: [%s]\n", __FUNCTION__) ;
        return *this ;
    }
    
    this->rnd = rnd ;
    return *this ;
}

Enemy &Enemy::setReserveArraySize(const int reserveCount) {
    if (reserveCount < 0) {
        SDL_Log("Reserve space can't be nagative\n") ;
        return *this ;
    }
    
    enemies.reserve(reserveCount) ;
    return *this ;
}

// Getters
bool Enemy::isCollided() const noexcept {
    return bCollided ;
}


// Functions
bool Enemy::init(std::random_device &rd, std::uniform_real_distribution<float> &spawnDist, std::uniform_real_distribution<float> speedDist) {
    
    if (!initTextures()) {
        bLoadFailed = true ;
        return false ;
    }
    
    // Initializing Random Generator
    gen.seed(rd()) ;
    this->spawnDist = spawnDist ;
    this->speedDist = speedDist ;
    enemyTypeDist = std::uniform_int_distribution<int>(0, 1) ;
    flyDistLocation = std::uniform_int_distribution<int>(150, 290) ;
    
    fCurrentSpawn = spawnDist(gen) ;
    return true ;
}

void Enemy::update(float dt, const SDL_FRect &playerRect) {
    fSpawnTimer += dt ;
    
    if (fSpawnTimer >= fCurrentSpawn) {
        fCurrentSpawn = spawnDist(gen) ;
        fSpawnTimer = 0.f ;
        
        int nStartY ;
        
        Base::EnemyType type = static_cast<Base::EnemyType>(enemyTypeDist(gen)) ;
        if (type == Base::EnemyType::FLY) {
            nStartY = flyDistLocation(gen) ;
            nTotalFrame = FLY_FRAMES ;
        } else if (type == Base::EnemyType::GROUND) {
            nTotalFrame = GROUND_FRAMES ;
        }
        
        enemies.push_back({(float) START_POINT, (float) nStartY, speedDist(gen), type, nTotalFrame}) ;
    }
    
    for (auto &enemy : enemies) {
        enemy.x -= (enemy.velocity * dt) ;
        if (enemy.x < -W_FRAME) {
            enemy.bAlive = false ;
        }
        
        
    }
    
    auto it = enemies.begin() ;
    while (it != enemies.end()) {
        if (!it->bAlive) {
            it = enemies.erase(it) ;
        } else {
            ++it ;
        }
    }
    
    animate(dt) ;
    checkCollision(playerRect) ;
}

void Enemy::render() {
    for (auto &enemy : enemies) {
        switch (enemy.type) {
            
            case Base::EnemyType::GROUND: {
                enemy.y = GROUND_Y ;
                currentTexture = enemyGroundTex ;
                break ;
            }
            
            case Base::EnemyType::FLY: {
                currentTexture = enemySkyTex ;
                break ;
            }
            
            [[unlikely]] default: {
                SDL_Log("Unexpected Enum Type\n\tNumber: %d\n\t[%s]\n", static_cast<int>(enemy.type), __FUNCTION__) ;
            }
        }
        
        dstRect.x = enemy.x ;
        dstRect.y = enemy.y ;
        srcRect.x = enemy.xSource ;
        srcRect.y = enemy.ySource ;
        SDL_FRect enemyRCollide = {enemy.x, enemy.y, (float) W_FRAME * 1.5f, (float) H_FRAME * 1.5f} ;
        enemyRCollide.x += ((W_FRAME / 2.f) * 1.5f) - 27.f ;
        enemyRCollide.w -= ((H_FRAME / 2.f) * 2.f) + 22.f ;
        enemyRCollide.y += ((W_FRAME / 2.f) * 1.5f) - 20.f ;
        enemyRCollide.h -= ((H_FRAME / 2.f) * 2.f) + 26.f ;
        SDL_RenderTextureRotated(rnd, currentTexture, &srcRect, &dstRect, 0, 0, SDL_FLIP_HORIZONTAL) ;
    }
}

void Enemy::cleanAll() {
    enemies.clear() ;
    bCollided = false ;
}


// Background Class

// Constructor
Background::Background(SDL_Renderer *rnd, std::string skyTexLocation, std::string groundTexLocation)
    : rnd(rnd), skyTexLoc((std::move(skyTexLocation))), groundTexLoc(std::move(groundTexLocation)) {
    
}

// Destructor
Background::~Background() {
    if (skyTex) {
        SDL_DestroyTexture(skyTex) ;
        skyTex = nullptr ;
    }
    
    if (groundTex) {
        SDL_DestroyTexture(groundTex) ;
        groundTex = nullptr ;
    }
}


// Setters
Background &Background::setSkyTexLocation(std::string location) {
    if (location.empty()) {
        SDL_Log("Provided Location is empty %s\n", __FUNCTION__) ;
    }
    skyTexLoc = location ;
    return *this ;
}

Background &Background::setGroundTexLocation(std::string location) {
    if (location.empty()) {
        SDL_Log("Provided Location is empty %s\n", __FUNCTION__) ;
    }
    groundTexLoc = location ;
    return *this ;
}

Background &Background::setRenderer(SDL_Renderer *&renderer) {
    rnd = renderer ;
    return *this ;
}

// Size Setter
Background &Background::setSkySize(int width, int height) {
    skyRect = {0, 0, (float) width, (float) height - 100} ;
    skyRect2 = {skyRect.w, skyRect.y, skyRect.w, skyRect.h} ;
    return *this ;
}

Background &Background::setGroundSize(int width, int height) {
    groundRect = {0, height - 100.f, (float) width, (float) 100} ;
    groundRect2 = {(float) groundRect.w, groundRect.y, groundRect.w, 100} ;
    return *this ;
}


// Getters

// Functions
bool Background::initTextures() {
    if (!rnd) { // Checks if renderer is not set
        SDL_Log("Provided renderer is null: [%s]\n", __FUNCTION__) ;
        bLoadFailed = true ;
        return false ;
    }
    
    // Loading Textures
    skyTex = IMG_LoadTexture(rnd, skyTexLoc.c_str()) ;
    if (!skyTex) {
        SDL_Log("Failed to Load sky Texture!: %s\n", SDL_GetError()) ;
        bLoadFailed = true ;
        return false ;
    }
    
    groundTex = IMG_LoadTexture(rnd, groundTexLoc.c_str()) ;
    if (!groundTex) {
        SDL_Log("Failed to Load Ground Texture!: %s\n", SDL_GetError()) ;
        bLoadFailed = true ;
        return false ;
    }
    
    return true ;    
}

void Background::update(float dt) {
    if (bLoadFailed) [[unlikely]] {
        SDL_Log("Failed to properly load textures!, SDL Error: %s\n", SDL_GetError()) ;
        return ;
    }
    
    groundRect.x -= V_BG * dt ;
    groundRect2.x -= V_BG * dt ;
    
    skyRect.x -= V_SKY * dt ;
    skyRect2.x -= V_SKY * dt ;
    
    
    if (groundRect.x + groundRect.w <= 0) {
        groundRect.x = groundRect2.x + groundRect2.w ;
    }
    
    if (groundRect2.x + groundRect2.w <= 0) {
        groundRect2.x = groundRect.x + groundRect.w ;
    }
    
    if (skyRect.x + skyRect.w <= 0) {
        skyRect.x = skyRect2.x + skyRect2.w ;
    }
    
    if (skyRect2.x + skyRect2.w <= 0) {
        skyRect2.x = skyRect.x + skyRect.w ;
    }
}

void Background::render() {
    // Rendering sky texture
    SDL_RenderTexture(rnd, skyTex, nullptr, &skyRect) ;
    SDL_RenderTexture(rnd, skyTex, nullptr, &skyRect2) ;
    
    // Rendering ground texture
    SDL_RenderTexture(rnd, groundTex, nullptr, &groundRect) ;
    SDL_RenderTexture(rnd, groundTex, nullptr, &groundRect2) ; 
}


// Player Class

// Functions
void Player::animate(float dt) {
    fTimer += dt ;
    if (fTimer >= FRAME_TIME) {
        fTimer -= FRAME_TIME ;
        
        sourceRect.x = W_FRAME * (nCurrentFrame % nFrameCount) ;
        if (nFrameCount != JUMPFALL_FRAMES) {
            nCurrentFrame = (nCurrentFrame + 1) % nFrameCount ;
        } else {
            if (nCurrentFrame < JUMPFALL_FRAMES - 1) {
                nCurrentFrame++ ;
            }
        }
    }
}

void Player::playJumpSound() {
    if (!bNoAudio) {
        if (MIX_GetTrackAudio(track) != audio_jump) {
            MIX_SetTrackAudio(track, audio_jump) ;
        }
        
        if (MIX_GetTrackGain(track) != audio_volume - 0.05f) [[unlikely]] {
            MIX_SetTrackGain(track, audio_volume - 0.05f) ;
        }
        
        MIX_PlayTrack(track, 0) ;
    }
}

void Player::playWalkSound(const float dt) {
    if (!bNoAudio) {
        fAudio_timer += dt ;
        
        if (fAudio_timer >= AUDIO_TIMER) {
            fAudio_timer = 0.f ;
            
            if (MIX_GetTrackAudio(track) != audio_walk) {
                MIX_SetTrackAudio(track, audio_walk) ;
            }
            
            if (MIX_GetTrackGain(track) != audio_volume) [[unlikely]] {
                MIX_SetTrackGain(track, audio_volume) ;
            }
            
            
            MIX_PlayTrack(track, 0) ;
        }
    }
}

// Helper
void Player::setDefaultTex(SDL_Texture *&tex, const int &frame_count) {
    if (currentTex == tex) [[likely]] {
        return ;
    }
    
    currentTex = tex ;
    nCurrentFrame = 0 ;
    nFrameCount = frame_count ;
    fTimer = 0.f ;
    sourceRect.x = 0.f ;
}

// Constructor
Player::Player(SDL_Renderer *rnd, std::string runTexLocation, std::string jumpTexLocation, std::string jumpFallTexLocation, std::string idleTexLocation)
    : rnd(rnd), runTexLoc(std::move(runTexLocation)), jumpTexLoc(std::move(jumpTexLocation)),
    jumpFallTexLoc(std::move(jumpFallTexLocation)), idleTexLoc(std::move(idleTexLocation)) {
    
    
}

// Destructor
Player::~Player() {
    if (track) {
        MIX_DestroyTrack(track) ;
        track = nullptr ;
    }
    
    if (audio_jump) {
        MIX_DestroyAudio(audio_jump) ;
        audio_jump = nullptr ;
    }
    
    if (audio_walk) {
        MIX_DestroyAudio(audio_walk) ;
        audio_walk = nullptr ;
    }
    
    if (runTex) {
        SDL_DestroyTexture(runTex) ;
        runTex = nullptr ;
    }
    
    if (jumpTex) {
        SDL_DestroyTexture(jumpTex) ;
        jumpTex = nullptr ;
    }
    
    if (jumpFallTex) {
        SDL_DestroyTexture(jumpFallTex) ;
        jumpFallTex = nullptr ;
    }
    
    if (idleTex) {
        SDL_DestroyTexture(idleTex) ;
        idleTex = nullptr ;
    }
}

// Setters

// Texture Setters
Player &Player::setRunTexLocation(std::string location) noexcept {
    if (!location.empty()) {
        runTexLoc = location ;
    } else {
        SDL_Log("Provided location is empty %s\n", __FUNCTION__) ;
    }
    return *this ;
}

Player &Player::setJumpTexLocation(std::string location) noexcept {
    if (!location.empty()) {
        jumpTexLoc = location ;
    } else {
        SDL_Log("Provided location is empty %s\n", __FUNCTION__) ;
    }
    return *this ;
}

Player &Player::setJumpFallTexLocation(std::string location) noexcept {
    if (!location.empty()) {
        jumpFallTexLoc = location ;
    } else {
        SDL_Log("Provided location is empty %s\n", __FUNCTION__) ;
    }
    return *this ;
}

Player &Player::setIdleTexLocation(std::string location) noexcept {
    if (!location.empty()) {
        idleTexLoc = location ;
    } else {
        SDL_Log("Provided location is empty %s\n", __FUNCTION__) ;
    }
    return *this ;
}


Player &Player::setRenderer(SDL_Renderer *&renderer) noexcept {
    rnd = renderer ;
    return *this ;
}

Player &Player::setPlayerStatus(bool alive) noexcept {
    bAlive = alive ;
    return *this ;
}

// Audio Setters

Player &Player::setPlayAudio(bool playAudio) noexcept {
    bNoAudio = playAudio ;
    return *this ;
}

Player &Player::setMixerAudio(MIX_Mixer *&mixer) noexcept {
    if (!mixer) {
        SDL_Log("Provided mixer is null [%s]", __FUNCTION__) ;
        return *this ;
    }
    this->mixer = mixer ;
    return *this ;
}

Player &Player::setAudioVolume(const float volume) noexcept {
    if (volume < 0.f) {
        SDL_Log("Can't assign negative volume [%s]\n", __FUNCTION__) ;
        return *this ;
    }
    
    audio_volume = volume ;
    return *this ;
}

// Audio Locations
Player &Player::setAudioJumpLocation(std::string location) noexcept {
    if (location.empty()) {
        SDL_Log("Provided location is empty [%s]\n", __FUNCTION__) ;
        return *this ;
    }
    
    audio_jumpLocation = location ;
    return *this ;
}

Player &Player::setAudioWalkLocation(std::string location) noexcept {
    if (location.empty()) {
        SDL_Log("Provided location is empty [%s]\n", __FUNCTION__) ;
        return *this ;
    }
    
    audio_walkLocation = location ;
    return *this ;
}


// Getters
const SDL_FRect &Player::getPlayerLocation() noexcept {
    playerRCollision = locationRect ;
    playerRCollision.x += ((W_FRAME / 2.f) * 1.5f) - 24.f ;
    playerRCollision.w -= ((H_FRAME / 2.f) * 2.f) + 60.f ;
    playerRCollision.y += ((W_FRAME / 2.f) * 1.5f) - 26.f ;
    playerRCollision.h -= ((H_FRAME / 2.f) * 1.5f) + 4.f ;
    
    return playerRCollision ;
}

bool Player::isAlive() noexcept {
    return bAlive ;
}

float *Player::getAudioVolume() noexcept {
    return &audio_volume ;
}

MIX_Track *Player::getAudioTrack() noexcept {
    return track ;
}

// Functions
void Player::jump(float dt) {
    fPlayerGravity = -710.f ;
    playJumpSound() ;
}

void Player::render() {
    SDL_RenderTexture(rnd, currentTex, &sourceRect, &locationRect) ;
}

void Player::update(float dt) {
    if (bLoadFailed) [[unlikely]] {
        SDL_Log("Failed to properly load textures!, SDL Error: %s\n", SDL_GetError()) ;
        return ;
    }
    
    const bool *keys = SDL_GetKeyboardState(nullptr) ;
    bool bSpaceK = keys[SDL_SCANCODE_SPACE] ;
    if (bSpaceK && !pStatus.bJump && !pStatus.bIdle) {
        pStatus.bJump = true ;
        pStatus.bIdle = false ;
        pStatus.bRun = false ;
        jump(dt) ;
    }
    
    if (pStatus.bIdle) {
        setDefaultTex(idleTex, IDLE_FRAMES) ;
    } else if (pStatus.bRun) {
        setDefaultTex(runTex, RUN_FRAMES) ;
        playWalkSound(dt) ;
    } else if (pStatus.bJump) {
        if (fPlayerGravity > 0.f) {
            setDefaultTex(jumpFallTex, JUMPFALL_FRAMES) ;
        } else {
            setDefaultTex(jumpTex, JUMP_FRAMES) ;
        }
    } else if (pStatus.bDeath) {
        // TODO: Implement Death animation and health in later
    }
    
    // Physics Gravity Player
    if (pStatus.bJump) {
        locationRect.y += fPlayerGravity * dt ;
        fPlayerGravity += fGravity * dt * 1.15f;
    }
    
    
    // Resetting Settings if player touched ground
    if (locationRect.y >= GROUND_Y) {
        locationRect.y = GROUND_Y ;
        fPlayerGravity = 0.f ;
        pStatus.bJump = false ;
        pStatus.bRun = true ;
    }
    
    animate(dt) ;
}

bool Player::initTextures() {
    runTex = IMG_LoadTexture(rnd, runTexLoc.c_str()) ;
    if (!runTex) {
        SDL_Log("Failed to Load Run Texture [%s]: %s\n", __FUNCTION__, SDL_GetError()) ;
        bLoadFailed = true ;
        return false ;
    }
    
    jumpTex = IMG_LoadTexture(rnd, jumpTexLoc.c_str()) ;
    if (!jumpTex) {
        SDL_Log("Failed to Load Jump Texture [%s]: %s\n", __FUNCTION__, SDL_GetError()) ;
        bLoadFailed = true ;
        return false ;
    }
    
    jumpFallTex = IMG_LoadTexture(rnd, jumpFallTexLoc.c_str()) ;
    if (!jumpFallTex) {
        SDL_Log("Failed to Load Jump Fall Texture [%s]: %s\n", __FUNCTION__, SDL_GetError()) ;
        bLoadFailed = true ;
        return false ;
    }
    
    idleTex = IMG_LoadTexture(rnd, idleTexLoc.c_str()) ;
    if (!idleTex) {
        SDL_Log("Failed to Load Idle Texture [%s]: %s\n", __FUNCTION__, SDL_GetError()) ;
        bLoadFailed = true ;
        return false ;
    }
    
    // Set a default texture for player
    setDefaultTex(idleTex, IDLE_FRAMES) ;
    return true ;
}

bool Player::initAudio() {
    if (bNoAudio) {
        return false ;
    }
    
    if (!mixer) {
        SDL_Log("mixer is null, call Player::setMixerAudio()\n") ;
        return false ;
    }
    
    if (audio_jumpLocation.empty()) {
        SDL_Log("Provided audio jump location is empty\n") ;
        return false ;
    }
    
    audio_jump = MIX_LoadAudio(mixer, audio_jumpLocation.c_str(), false) ;
    if (!audio_jump) {
        SDL_Log("Failed to load audio jump! [%s]: %s\n", __FUNCTION__, SDL_GetError()) ;
        return false ;
    }
    
    audio_walk = MIX_LoadAudio(mixer, audio_walkLocation.c_str(), false) ;
    if (!audio_walk) {
        SDL_Log("Failed to load audio walk! [%s]: %s\n", __FUNCTION__, SDL_GetError()) ;
        return false ;
    }
    
    track = MIX_CreateTrack(mixer) ;
    if (!track) {
        SDL_Log("Failed to create track! [%s], %s\n", __FUNCTION__, SDL_GetError()) ;
        return false ;
    }
    
    if (!MIX_SetTrackAudio(track, audio_jump)) {
        SDL_Log("Failed to set audio in track [%s]: %s\n", __FUNCTION__, SDL_GetError()) ;
    }
    return true ;
}

void Player::start() {
    if (!pStatus.bIdle) return ;
    
    pStatus.bRun = true ;
    pStatus.bIdle = false ;
    
    // Gravity reset
    fPlayerGravity = 0.f ;
    
    // Timer Animation Reset
    fTimer = 0.f ;
    nCurrentFrame = 0 ;
    nFrameCount = 0 ;
    
    // Player Rect Reset
    sourceRect.x = 0 ;
    sourceRect.y = 0 ;
    locationRect.x = 100 ;
    locationRect.y = GROUND_Y ;
}

void Player::reset() {
    pStatus.bIdle = true ;
    pStatus.bRun = false ;
    pStatus.bJump = false ;
    pStatus.bDeath = false ;
    
    fPlayerGravity = 0.f ;
    
    // Timer Animation Reset
    fTimer = 0.f ;
    nCurrentFrame = 0 ;
    nFrameCount = 0 ;
    
    // Player Rect Reset
    sourceRect.x = 0 ;
    sourceRect.y = 0 ;
    locationRect.x = 100 ;
    locationRect.y = GROUND_Y ;
}