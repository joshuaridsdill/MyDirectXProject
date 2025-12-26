#include "Game.h"

void Game::Initialize()
{
    if (m_hInstance == NULL)
    {
		m_hInstance = (HINSTANCE)GetModuleHandle(NULL);
    }

	WNDCLASS wc = {};
	wc.lpfnWndProc = GameWindowProc;
	wc.hInstance = m_hInstance;
	wc.lpszClassName = L"MyDirectXGameClass";
	wc.style = CS_DBLCLKS;
	wc.hCursor = LoadCursor(NULL, IDC_CROSS);
	wc.lpszMenuName = NULL;
	wc.hbrBackground = (HBRUSH)GetStockObject(BLACK_BRUSH);
	if (!RegisterClass(&wc))
	{
		return;
	}

    RECT m_rc = {};
    int x = CW_USEDEFAULT;
    int y = CW_USEDEFAULT;

    HMENU m_hMenu = NULL;

    int nDefaultWidth = 640;
    int nDefaultHeight = 480;
    SetRect(&m_rc, 0, 0, nDefaultWidth, nDefaultHeight);
    AdjustWindowRect(
        &m_rc,
        WS_OVERLAPPEDWINDOW,
        (m_hMenu != NULL) ? true : false
    );

    // Create the window for our viewport.
    m_gameWindow = CreateWindow(
        L"MyDirectXGameClass",
        L"Main Window",
        WS_OVERLAPPEDWINDOW,
        x, y,
        (m_rc.right - m_rc.left), (m_rc.bottom - m_rc.top),
        0,
        m_hMenu,
        m_hInstance,
        this
    );

    if (m_gameWindow == NULL)
    {
        return;
    }

    D3D_FEATURE_LEVEL levels[] = {
    D3D_FEATURE_LEVEL_11_1,
    D3D_FEATURE_LEVEL_11_0,
    D3D_FEATURE_LEVEL_10_1,
    D3D_FEATURE_LEVEL_10_0,
    D3D_FEATURE_LEVEL_9_3,
    D3D_FEATURE_LEVEL_9_2,
    D3D_FEATURE_LEVEL_9_1,
    };

    UINT deviceFlags = D3D11_CREATE_DEVICE_BGRA_SUPPORT;

#if defined(DEBUG) || defined(_DEBUG)
    deviceFlags |= D3D11_CREATE_DEVICE_DEBUG;
#endif

    HRESULT hr = D3D11CreateDevice(
        nullptr,                    // Specify nullptr to use the default adapter.
        D3D_DRIVER_TYPE_HARDWARE,   // Create a device using the hardware graphics driver.
        0,                          // Should be 0 unless the driver is D3D_DRIVER_TYPE_SOFTWARE.
        deviceFlags,                // Set debug and Direct2D compatibility flags.
        levels,                     // List of feature levels this app can support.
        ARRAYSIZE(levels),          // Size of the list above.
        D3D11_SDK_VERSION,          // Always set this to D3D11_SDK_VERSION for Windows Store apps.
        &device,                    // Returns the Direct3D device created.
        &m_featureLevel,            // Returns feature level of device created.
        &context                    // Returns the device immediate context.
    );

    if (FAILED(hr))
    {
    }

    device.As(&m_pd3dDevice);
    context.As(&m_pd3dDeviceContext);

	ShowWindow(m_gameWindow, SW_SHOW);
}

void Game::Update()
{
}

void Game::Render()
{
}

void Game::PresentFrame()
{
}

inline WCHAR Game::GetFullPath()
{
	return (WCHAR)GetModuleFileName(NULL, m_fullPath, MAX_PATH);
}

LRESULT CALLBACK Game::GameWindowProc(
    HWND hWnd,
    UINT uMsg,
    WPARAM wParam,
    LPARAM lParam
)
{
    Game* pThis;
    if (uMsg == WM_NCCREATE)
    {
        pThis = static_cast<Game*>(reinterpret_cast<CREATESTRUCT*>(lParam)->lpCreateParams);

        SetLastError(0);
        if (!SetWindowLongPtr(hWnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(pThis)))
        {
            if (GetLastError() != 0)
                return FALSE;
        }
    }
    else
    {
        pThis = reinterpret_cast<Game*>(GetWindowLongPtr(hWnd, GWLP_USERDATA));
    }

    switch (uMsg)
    {
    case WM_CLOSE:
    {
        HMENU hMenu;
        hMenu = GetMenu(hWnd);
        if (hMenu != NULL)
        {
            DestroyMenu(hMenu);
        }
        DestroyWindow(hWnd);
        UnregisterClass(
            L"MyDirectXGameClass",
            pThis->m_hInstance
        );
        return 0;
    }
    case WM_DESTROY:
        PostQuitMessage(0);
        break;
    }

    return DefWindowProc(hWnd, uMsg, wParam, lParam);
}
