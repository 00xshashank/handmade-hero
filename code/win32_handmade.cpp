#include <windows.h>
#include <stdint.h>
#include <Xinput.h>

#define local_persist static
#define global_variable static
#define internal static

struct win32_offscreen_buffer {
	BITMAPINFO Info;
	void* Memory;
	int Width;
	int Height;
	int BytesPerPixel;
};

global_variable bool GlobalRunning;

win32_offscreen_buffer GlobalBackBuffer = {};

internal void
RenderGradient(win32_offscreen_buffer* Buffer, int XOffset, int YOffset) {
	uint32_t *Row = (uint32_t *) Buffer->Memory;
	for (int Y = 0; Y < Buffer->Height; Y++) {
		uint32_t *Pixel = Row;

		for (int X = 0; X < Buffer->Width; X++) {
			*Pixel++ = (((uint8_t)(XOffset + X)) << 8) | ((uint8_t)(YOffset + Y));
		}

		Row += Buffer->Width;
	}
}

internal void 
Win32ResizeDIBSection(win32_offscreen_buffer *Buffer, int Width, int Height) {
	OutputDebugStringA("Win32ResizeDIBSection called\n");

	if (Buffer->Memory) {
		VirtualFree(Buffer->Memory, 0, MEM_RELEASE);
	}

	Buffer->Height = Height;
	Buffer->Width = Width;

	Buffer->Info.bmiHeader.biSize = sizeof(Buffer->Info.bmiHeader);
	Buffer->Info.bmiHeader.biWidth = Buffer->Width;
	Buffer->Info.bmiHeader.biHeight = -Buffer->Height;
	Buffer->Info.bmiHeader.biPlanes = 1;
	Buffer->Info.bmiHeader.biBitCount = 32;
	Buffer->Info.bmiHeader.biCompression = BI_RGB;

	int BitmapSize = Buffer->BytesPerPixel * Buffer->Height * Buffer->Width;
	Buffer->Memory = VirtualAlloc(0, BitmapSize, MEM_COMMIT, PAGE_READWRITE);
}

internal void 
Win32UpdateWindow(HDC DeviceContext, RECT WindowRect, win32_offscreen_buffer Buffer, int X, int Y, int Width, int Height) {
	OutputDebugStringA("Win32UpdateWindow called\n");
	// StretchDIBits --> Paint to the full width and height of the window first, then worry about partial updates
	int WindowWidth = WindowRect.right - WindowRect.left;
	int WindowHeight = WindowRect.bottom - WindowRect.top;

	StretchDIBits(
		DeviceContext,
		0, 0, WindowWidth, WindowHeight,
		0, 0, Buffer.Width, Buffer.Height,
		Buffer.Memory,
		&Buffer.Info,
		DIB_RGB_COLORS,
		SRCCOPY
	);
}

internal LRESULT 
Win32WindowProc(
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
			// Win32ResizeDIBSection(&GlobalBackBuffer, WindoWidth, WindowHeight);
			
			Win32UpdateWindow(DeviceContext, ClientRect, GlobalBackBuffer, 0, 0, 0, 0);
			EndPaint(Window, &PaintStruct);
		} break;

		case WM_CLOSE: {
			OutputDebugStringA("WM_CLOSE\n");

			GlobalRunning = false;
		} break;

		case WM_DESTROY: {
			OutputDebugStringA("WM_DESTROY\n");

			GlobalRunning = false;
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

	GlobalBackBuffer.BytesPerPixel = 4;
	Win32ResizeDIBSection(&GlobalBackBuffer, 1280, 720);

	WindowClass.cbSize = sizeof(WindowClass);
	WindowClass.style = CS_HREDRAW|CS_VREDRAW;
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
			GlobalRunning = true;

			int XOffset = 0;
			int YOffset = 0;

			while (GlobalRunning) { 
				MSG Message;
				while (PeekMessage(&Message, 0, 0, 0, PM_REMOVE)) {
					TranslateMessage(&Message);
					DispatchMessage(&Message);
				}
				
				RenderGradient(&GlobalBackBuffer, XOffset, YOffset);

				PAINTSTRUCT PaintStruct;
				HDC DeviceContext = GetDC(WindowHandle);
				RECT ClientRect;
				GetClientRect(WindowHandle, &ClientRect);
				Win32UpdateWindow(DeviceContext, ClientRect, GlobalBackBuffer, 0, 0, 0, 0);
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