#include "pch.h"

void Button::SetTexture(State state, cpu_texture* pTexture)
{
    m_textures[state] = pTexture;
    if (state == Normal && m_buttonSprite->pTexture == nullptr)
        m_buttonSprite->pTexture = pTexture;
    m_buttonSprite->CenterAnchor();
}

void Button::SetEnabled(bool enabled)
{
    m_state = enabled ? Normal : Disabled;
    ApplyTexture();
}


bool Button::Contains(int px, int py) const
{
    const int left = m_buttonSprite->x - m_buttonSprite->anchorX;
    const int top = m_buttonSprite->y - m_buttonSprite->anchorY;
    
    return px >= left && px < left + m_width && py >= top && py < top + m_height;
}
