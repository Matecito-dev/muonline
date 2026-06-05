#include "stdafx.h"
#include "Core/Utilities/LoadingProgress.h"

namespace Core
{

LoadingProgress& LoadingProgress::Instance()
{
    static LoadingProgress lp;
    return lp;
}

void LoadingProgress::BeginPhase(const char* label, int totalItems)
{
    m_label = label;
    m_total = (totalItems > 0) ? totalItems : 1;
    m_current = 0;
    m_active = true;
}

void LoadingProgress::Advance(int by)
{
    if (!m_active)
        return;

    m_current += by;
    if (m_current > m_total)
        m_current = m_total;
}

void LoadingProgress::EndPhase()
{
    m_current = m_total;
    m_active = false;
}

bool LoadingProgress::IsActive() const { return m_active; }

const char* LoadingProgress::GetLabel() const { return m_label; }

float LoadingProgress::GetFraction() const
{
    if (m_total <= 0)
        return 0.0f;
    return static_cast<float>(m_current) / static_cast<float>(m_total);
}

int LoadingProgress::GetCurrent() const { return m_current; }

int LoadingProgress::GetTotal() const { return m_total; }

}
