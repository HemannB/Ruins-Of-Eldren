#pragma once

#ifndef RUINS_ASSET_DIRECTORY
#define RUINS_ASSET_DIRECTORY "assets"
#endif

namespace Config {
constexpr int kWindowWidth = 1280;
constexpr int kWindowHeight = 720;
constexpr char kWindowTitle[] = "Ruins of Eldren";
constexpr float kMaximumDeltaTime = 0.05F;
constexpr float kCameraHeight = 0.8F;
constexpr float kMouseSensitivity = 0.1F;
constexpr float kCameraPitchLimit = 85.0F;
constexpr float kFieldOfView = 55.0F;
constexpr float kNearPlane = 0.1F;
constexpr float kFarPlane = 320.0F;
constexpr float kMovementSpeed = 8.0F;
constexpr float kRunMultiplier = 1.55F;
constexpr float kTerrainRadius = 256.0F;
constexpr float kForestTileSize = 80.0F;
constexpr float kFogDensity = 0.0095F;
constexpr float kFogColor[] = {0.13F, 0.18F, 0.26F, 1.0F};
constexpr float kMoonAmbient[] = {0.24F, 0.28F, 0.36F, 1.0F};
constexpr float kMoonDiffuse[] = {0.36F, 0.42F, 0.56F, 1.0F};
constexpr float kMoonDirection[] = {-0.20F, 0.65F, -0.70F, 0.0F};
// Sprites ja tem sombras pintadas; a cor nao depende da normal do billboard.
constexpr float kSpriteTint[] = {0.82F, 0.87F, 0.98F, 1.0F};
constexpr float kTreeTint[] = {0.60F, 0.67F, 0.82F, 1.0F};
constexpr float kBoxWidth = 1.2F;
constexpr float kBoxHeight = 0.64F;
constexpr float kBoxCollisionHalfDepth = 0.4F;
constexpr int kFogParticleCount = 160;
constexpr float kFogParticleRange = 38.0F;
constexpr float kFogParticleOpacity = 0.07F;
constexpr float kCastleX = 0.0F;
constexpr float kCastleY = -2.0F;
constexpr float kCastleZ = -68.0F;
constexpr float kCastleWidth = 23.0F;
constexpr float kCastleHeight = 17.0F;
constexpr float kCastleCollisionHalfDepth = 0.6F;
constexpr float kBossX = kCastleX;
constexpr float kBossY = -1.0F;
constexpr float kBossZ = kCastleZ + 10.0F;
constexpr float kBossWidth = 3.2F;
constexpr float kBossHeight = 3.2F;
constexpr float kRadiansToDegrees = 180.0F / 3.14159265F;
} // namespace Config
