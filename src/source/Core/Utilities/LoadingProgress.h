#pragma once

namespace Core
{

class LoadingProgress
{
public:
    static LoadingProgress& Instance();

    void BeginPhase(const char* label, int totalItems);
    void Advance(int by = 1);
    void EndPhase();

    bool IsActive() const;
    const char* GetLabel() const;
    float GetFraction() const;
    int GetCurrent() const;
    int GetTotal() const;

private:
    LoadingProgress() = default;

    const char* m_label = nullptr;
    int m_current = 0;
    int m_total = 0;
    bool m_active = false;
};

}
