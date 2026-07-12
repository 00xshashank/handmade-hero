#include <windows.h>

// Day 2
// WM_PAINT, BeginPaint, EndPaint, PatBlt

LRESULT Win32WindowProc(
	HWND Window,
	UINT Message,
	WPARAM wParam,
	LPARAM lParam
)
{
	LRESULT Result = 0;

	switch (Message) {
		case WM_ACTIVATE: {
			OutputDebugStringA("WM_ACTIVATE");
		} break;

		case WM_SIZE: {
			OutputDebugStringA("WM_SIZE");
		} break;

		case WM_PAINT: {
			OutputDebugStringA("WM_PAINT");

			static DWORD op = BLACKNESS;

			PAINTSTRUCT PaintStruct;
			HDC DeviceContext = BeginPaint(Window, &PaintStruct);
			if (op == BLACKNESS) {
				op = WHITENESS;
			} else {
				op = BLACKNESS;
			}
			PatBlt(DeviceContext, 0, 0, PaintStruct.rcPaint.right - PaintStruct.rcPaint.left, PaintStruct.rcPaint.bottom - PaintStruct.rcPaint.top, op);
			EndPaint(Window, &PaintStruct);
		} break;

		case WM_CLOSE: {
			OutputDebugStringA("WM_CLOSE");
		} break;

		case WM_DESTROY: {
			OutputDebugStringA("WM_DESTROY");
		} break;

		default: {
			OutputDebugStringA("Default Message");
			Result = DefWindowProc(Window, Message, wParam, lParam);
		};
	}

	return Result;
}

int WinMain(
  HINSTANCE Instance,
  HINSTANCE PrevInstance,
  LPSTR     commandLine,
  int       showCommand
) {
	WNDCLASSEX WindowClass = {};
	WindowClass.cbSize = sizeof(WindowClass);
	WindowClass.style = CS_CLASSDC;
	WindowClass.lpfnWndProc = Win32WindowProc;
	WindowClass.cbClsExtra = 0;
	WindowClass.hInstance = Instance;
	WindowClass.lpszClassName = "HandmadeHero";

	if (RegisterClassEx(&WindowClass)) {
		HWND WindowHandle = CreateWindowEx(
			0,
			WindowClass.lpszClassName,
			"Handmade Hero",
			WS_OVERLAPPEDWINDOW | WS_VISIBLE,
			CW_USEDEFAULT, CW_USEDEFAULT,
			CW_USEDEFAULT, CW_USEDEFAULT,
			0, 0,
			Instance,
			0
		);

		if (WindowHandle) {
			MSG message;

			while (GetMessage(&message, 0, 0, 0)) {
				TranslateMessage(&message);
				DispatchMessage(&message);
			}
		} else {
			// Log
		}
	} else {
		// Log
	}

    return 0;
}