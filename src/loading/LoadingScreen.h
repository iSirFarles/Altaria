
#pragma once

#include "raylib.h"

#include <array>

class LoadingScreen
{
private:
    static constexpr int ARTWORK_COUNT = 27;
    static constexpr float ARTWORK_DURATION = 0.12f;

    int totalTasks;
    int completedTasks;
    const char* currentTask;
    Texture2D artwork;
    bool artworkLoaded;
    std::array<int, ARTWORK_COUNT> artworkOrder;
    int artworkIndex;
    int lastArtworkNumber;
    int completedArtworkLoops;
    float artworkTimer;

    void ShuffleArtworkOrder();
    bool LoadArtwork(int artworkNumber);
    void AdvanceArtwork();

public:
    LoadingScreen();

    bool Load();
    void Unload();

    void Start(int tasks);
    void CompleteTask(const char* taskName);
    void Update(float deltaTime);

    void Draw(Texture2D background, bool backgroundLoaded) const;

    bool IsComplete() const;
    float GetProgress() const;
    int GetCompletedArtworkLoops() const;
};
