//--------------------------------------------------------------------------------------
// DolphinSample.h
//
// Modified version by jthecodebuilder and Joshua-Ashton (GitHub)
//
// Originally coded by
// Advanced Technology Group (ATG)
// Copyright (C) Microsoft Corporation. All rights reserved.
//--------------------------------------------------------------------------------------

#pragma once

#include "SpriteFont.h"
#include "SpriteBatch.h"
#include "DeviceResources.h"
#include "StepTimer.h"
#include "Dolphin.h"

#include <memory.h>

// A basic sample implementation that creates a D3D11 device and
// provides a render loop.
class Sample
{
public:

	Sample() noexcept(false);
	~Sample() = default;

	Sample(Sample&&) = default;
	Sample& operator= (Sample&&) = default;

	Sample(Sample const&) = delete;
	Sample& operator= (Sample const&) = delete;

	// Initialization and management
	void Initialize(IUnknown* window, int width, int height, DXGI_MODE_ROTATION rotation);

	// Basic render loop
	void Tick();

	// Messages
	void OnActivated();
	void OnDeactivated();
	void OnSuspending();
	void OnResuming();
	void OnWindowSizeChanged(int width, int height, DXGI_MODE_ROTATION rotation);
	void ValidateDevice();
	void OnPointerPressed(int x, int y);  // 指针输入（输出像素坐标）
	void OnPointerReleased(int x, int y);

	// Properties
	void GetDefaultSize(int& width, int& height) const;

private:

    void RenderFPS();
    void RenderCPUInfo();           // 新增
    void InitializeCPUInfo();       // 新增
    void AddDolphin();
    void RemoveDolphin();
    void Update(DX::StepTimer const& timer);
    void Render();

    void Clear();

    void CreateDeviceDependentResources();
    void CreateWindowSizeDependentResources();

    void SetWaterColor(float red, float green, float blue);

    void DrawDolphin(Dolphin &dolphin);
    
    // Device resources.
    std::unique_ptr<DX::DeviceResources>            m_deviceResources;
                                                     
    // Rendering loop timer.                         
    uint64_t                                        m_frame;
    DX::StepTimer                                   m_timer;
                                                     
    // Input devices.                                
    std::unique_ptr<DirectX::GamePad>       m_gamePad;
    std::unique_ptr<DirectX::Keyboard>      m_keyboard;
    std::unique_ptr<DirectX::Mouse>         m_mouse;

    DirectX::GamePad::ButtonStateTracker    m_gamePadButtons;
    DirectX::Keyboard::KeyboardStateTracker m_keyboardButtons;
    bool                                    m_gamepadPresent;

    // DirectXTK objects.
    std::unique_ptr<DirectX::GraphicsMemory>        m_graphicsMemory;
                                                     
    // DirectXTK objects                             
    std::unique_ptr<DirectX::CommonStates>          m_states;
    std::unique_ptr<DirectX::EffectFactory>         m_fxFactory;
                                                     
    // Game state                                    
    Microsoft::WRL::ComPtr<ID3D11Buffer>            m_VSConstantBuffer;
    Microsoft::WRL::ComPtr<ID3D11Buffer>            m_PSConstantBuffer;
    Microsoft::WRL::ComPtr<ID3D11SamplerState>      m_pSamplerMirror;
                                                     
    // Transform matrices                            
    DirectX::SimpleMath::Matrix                     m_matView;
    DirectX::SimpleMath::Matrix                     m_matViewBase;   // 未做屏幕方向补偿的视图矩阵
    DirectX::SimpleMath::Matrix                     m_matProj;
                                                     
    // array of dolphins                             
    std::array<std::shared_ptr<Dolphin>, 4>         m_dolphins;
    unsigned int                                    m_dolphinCount;

    // Seafloor object
    std::unique_ptr<DirectX::Model>                 m_seafloor;
    std::unique_ptr<DirectX::IEffect>               m_seaEffect;
    Microsoft::WRL::ComPtr<ID3D11ShaderResourceView> m_seaFloorTextureView;
    Microsoft::WRL::ComPtr<ID3D11InputLayout>       m_seaFloorVertexLayout;

    // Water caustics
    Microsoft::WRL::ComPtr<ID3D11ShaderResourceView> m_causticTextureViews[32];
    unsigned int                                    m_currentCausticTextureView;
    Microsoft::WRL::ComPtr<ID3D11PixelShader>       m_pixelShader;

    // 屏幕（物理）方向下的像素尺寸：90/270 度时和 back buffer 交换过的宽高相反，
    // HUD 排版和指针命中都按这个尺寸算。
    int                                             m_displayWidth;
    int                                             m_displayHeight;

    float                                           m_waterColor[4];
    float                                           m_ambient[4];

    // Shader resource view for the whole screen
    // This is the input to the FrontPanelRender target
    Microsoft::WRL::ComPtr<ID3D11ShaderResourceView> m_mainRenderTargetSRV;

    // FPS Display
    std::unique_ptr<DirectX::SpriteBatch>          m_spriteBatch;
    std::unique_ptr<DirectX::SpriteFont>           m_spriteFont;
    wchar_t                                        m_fpsText[32];
    wchar_t                                        m_resText[64];
    float                                          m_fpsUpdateTimer;
    uint32_t                                       m_fpsFrameCount;
    bool                                           m_fpsEnabled;

    // 海豚数量按钮
    Microsoft::WRL::ComPtr<ID3D11ShaderResourceView> m_whiteTextureSRV;
    DirectX::SimpleMath::Rectangle                  m_btnAddRect;
    DirectX::SimpleMath::Rectangle                  m_btnSubRect;
    wchar_t                                         m_dolphinText[64];
    int                                             m_pressedButton;    // 0=无, 1=加, 2=减, 3=解锁帧率复选框

    // 解锁帧率复选框（位于 Number 行下方）
    DirectX::SimpleMath::Rectangle                  m_unlockFpsRect;
    DirectX::SimpleMath::Rectangle                  m_unlockFpsHitRect;
    bool                                            m_unlockFpsEnabled;

    // CPU 信息显示
    wchar_t                                        m_cpuText[256]; 
    wchar_t                                        m_gpuText[256];
    wchar_t                                        m_archText[64];       
    wchar_t                                        m_osText[128];
    DirectX::SimpleMath::Vector2                   m_cpuTextSize; 
    DirectX::SimpleMath::Vector2                   m_gpuTextSize;
    DirectX::SimpleMath::Vector2                   m_archTextSize;

    bool                                           m_isArmPlatform;    // 标记当前是否是 ARM 平台
};
