
#pragma once

#include "raylib.h"

class LoadingScreen
{
private:
    int totalTasks;
    int completedTasks;
    const char* currentTask;

public:
    LoadingScreen();

    void Start(int tasks);
    void CompleteTask(const char* taskName);

    void Draw(Texture2D background, bool backgroundLoaded) const;

    bool IsComplete() const;
    float GetProgress() const;
};
