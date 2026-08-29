#include <windows.h>
#include <stdint.h>

#define local_persist static
#define global_variable static
#define internal static

global_variable bool Running;

global_variable BITMAPINFO BitmapInfo;
global_variable void* BitmapMemory;
global_variable int BitmapWidth;
global_variable int BitmapHeight;
global_variable int BytesPerPixel = 4;

internal void
RenderGradient(int XOffset, int YOffset) {
	uint32_t *Row = (uint32_t *) BitmapMemory;
	for (int Y = 0; Y < BitmapHeight; Y++) {
		uint32_t *Pixel = Row;

		for (int X = 0; X < BitmapWidth; X++) {
			*Pixel++ = (((uint8_t)(XOffset + X)) << 8) | ((uint8_t)(YOffset + Y));
		}

		Row += BitmapWidth;
	}
}

internal void 
Win32ResizeDIBSection(int Width, int Height) {
	OutputDebugStringA("Win32ResizeDIBSection called\n");

	if (BitmapMemory) {
		VirtualFree(BitmapMemory, 0, MEM_RELEASE);
	}

	BitmapHeight = Height;
	BitmapWidth = Width;

	BitmapInfo.bmiHeader.biSize = sizeof(BitmapInfo.bmiHeader);
	BitmapInfo.bmiHeader.biWidth = BitmapWidth;
	BitmapInfo.bmiHeader.biHeight = -BitmapHeight;
	BitmapInfo.bmiHeader.biPlanes = 1;
	BitmapInfo.bmiHeader.biBitCount = 32;
	BitmapInfo.bmiHeader.biCompression = BI_RGB;

	int BitmapSize = BytesPerPixel * BitmapHeight * BitmapWidth;
	BitmapMemory = VirtualAlloc(0, BitmapSize, MEM_COMMIT, PAGE_READWRITE);
}

internal void 
Win32UpdateWindow(HDC DeviceContext, RECT* WindowRect, int X, int Y, int Width, int Height) {
	OutputDebugStringA("Win32UpdateWindow called\n");
	// StretchDIBits --> Paint to the full width and height of the window first, then worry about partial updates
	int WindowWidth = WindowRect->right - WindowRect->left;
	int WindowHeight = WindowRect->bottom - WindowRect->top;

	StretchDIBits(
		DeviceContext,
		0, 0, WindowWidth, WindowHeight,
		0, 0, BitmapWidth, BitmapHeight,
		BitmapMemory,
		&BitmapInfo,
		DIB_RGB_COLORS,
		SRCCOPY
	);
}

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
			OutputDebugStringA("WM_ACTIVATE\n");
		} break;

		case WM_SIZE: {
			PAINTSTRUCT PaintStruct;
			HDC DeviceContext = BeginPaint(Window, &PaintStruct);
			RECT ClientRect;
			GetClientRect(Window, &ClientRect);

			int WindoWidth = ClientRect.right - ClientRect.left;
			int WindowHeight = ClientRect.bottom - ClientRect.top;
			Win32ResizeDIBSection(WindoWidth, WindowHeight);
			
			Win32UpdateWindow(DeviceContext, &ClientRect, 0, 0, 0, 0);
			EndPaint(Window, &PaintStruct);

			OutputDebugStringA("WM_SIZE\n");
		} break;

		case WM_PAINT: {
			OutputDebugStringA("WM_PAINT\n");

			PAINTSTRUCT PaintStruct;
			HDC DeviceContext = BeginPaint(Window, &PaintStruct);
			RECT ClientRect;
			GetClientRect(Window, &ClientRect);

			int WindoWidth = ClientRect.right - ClientRect.left;
			int WindowHeight = ClientRect.bottom - ClientRect.top;
			Win32ResizeDIBSection(WindoWidth, WindowHeight);
			
			Win32UpdateWindow(DeviceContext, &ClientRect, 0, 0, 0, 0);
			EndPaint(Window, &PaintStruct);
		} break;

		case WM_CLOSE: {
			OutputDebugStringA("WM_CLOSE\n");

			Running = false;
		} break;

		case WM_DESTROY: {
			OutputDebugStringA("WM_DESTROY\n");

			Running = false;
		} break;

		default: {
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
			Running = true;

			int XOffset = 0;
			int YOffset = 0;

			while (Running) { 
				MSG Message;
				while (PeekMessage(&Message, 0, 0, 0, PM_REMOVE)) {
					TranslateMessage(&Message);
					DispatchMessage(&Message);
				}
				
				RenderGradient(XOffset, YOffset);

				PAINTSTRUCT PaintStruct;
				HDC DeviceContext = GetDC(WindowHandle);
				RECT ClientRect;
				GetClientRect(WindowHandle, &ClientRect);
				Win32UpdateWindow(DeviceContext, &ClientRect, 0, 0, 0, 0);
				ReleaseDC(WindowHandle, DeviceContext);
				
				XOffset++;
				YOffset++;
			}
		} else {
			// Log
		}
	} else {
		// Log
	}

    return 0;
}