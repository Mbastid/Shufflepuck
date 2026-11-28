#pragma once

#include "pch.h"

struct Button
{
public:
    enum State { Normal, Hover, Pressed, Disabled, StateCount };

public:
    cpu_sprite* m_buttonSprite;  
    int m_width;
    int m_height;

public:
     Button(int x, int y, int width, int height, cpu_sprite* sprite) : m_width(width), m_height(height), m_buttonSprite(sprite)
    {
        m_buttonSprite = cpuEngine.CreateSprite();
        m_buttonSprite->x = x;
        m_buttonSprite->y = y;
        for (int i = 0; i < StateCount; i++)
            m_textures[i] = nullptr;
    }


    void SetTexture(State state, cpu_texture* pTexture);

    void SetOnClick(std::function<void()> callback) { m_onClick = std::move(callback); }

    void SetPosition(int x, int y) { m_buttonSprite->x = x;  m_buttonSprite->y = y; }
    void SetVisible(bool visible) { m_buttonSprite->visible = visible; }

    void SetEnabled(bool enabled);

    bool IsEnabled() const { return m_state != Disabled; }

    bool Contains(int px, int py) const;

    void Update(int mouseX, int mouseY, bool mouseDown)
    {
        if (m_state == Disabled || !m_buttonSprite->visible)
            return;

        const bool inside = Contains(mouseX, mouseY);

        State previous = m_state;
        if (inside && mouseDown) 
            m_state = Pressed;
        else if (inside)         
            m_state = Hover;
        else                     
            m_state = Normal;

        if (previous == Pressed && !mouseDown && inside && m_onClick)
            m_onClick();

        if (m_state != previous)
            ApplyTexture();
    }

private:
    void ApplyTexture()
    {
        cpu_texture* pTexture = m_textures[m_state];
        if (pTexture == nullptr)
            pTexture = m_textures[Normal];
        if (pTexture != nullptr)
            m_buttonSprite->pTexture = pTexture;
    }

private:
    State m_state = Normal;
    cpu_texture* m_textures[StateCount];
    std::function<void()> m_onClick;
};