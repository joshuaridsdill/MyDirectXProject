#pragma once

#include "pch.h"

class Game
{
public:
	WCHAR m_fullPath[MAX_PATH];
public:
	Game() = default;
	void Initialize();
	void Update();
	void Render();
	void PresentFrame();

	inline WCHAR GetFullPath();
private:
	HINSTANCE m_hInstance;
	HWND m_gameWindow;

	Microsoft::WRL::ComPtr<ID3D11Device>        device;
	Microsoft::WRL::ComPtr<ID3D11DeviceContext> context;
	D3D_FEATURE_LEVEL m_featureLevel;
private:
	static LRESULT CALLBACK GameWindowProc(
		HWND hWnd,
		UINT uMsg,
		WPARAM wParam,
		LPARAM lParam
	);

	Microsoft::WRL::ComPtr<ID3D11Device> m_pd3dDevice;
	Microsoft::WRL::ComPtr<ID3D11DeviceContext> m_pd3dDeviceContext;
};