#include "applicationclass.h"

ApplicationClass::ApplicationClass()
{
	m_Direct3D = 0;
	m_Camera = 0;
	m_TextureShader = 0;
	m_Sprite = 0;
	m_Timer = 0;
}

ApplicationClass::ApplicationClass(const ApplicationClass& other)
{
}

ApplicationClass::~ApplicationClass()
{
}

bool ApplicationClass::Initialize(int screenWidth, int screenHeight, HWND hwnd)
{
	char spriteFilename[128]; 
	bool result;

	// Direct3D 객체를 생성하고 초기화
	m_Direct3D = new D3DClass;
	if(!m_Direct3D)
	{
		return false;
	}

	result = m_Direct3D->Initialize(screenWidth, screenHeight, VSYNC_ENABLED, hwnd, FULL_SCREEN, SCREEN_DEPTH, SCREEN_NEAR);
	if(!result)
	{
		MessageBox(hwnd, L"Could not initialize Direct3D.", L"Error", MB_OK);
		return false;
	}
	
	// 카메라 객체를 생성.
	m_Camera = new CameraClass;
	if (!m_Camera)
	{
		return false;
	}

	// 카메라의 초기 위치를 설정.
	m_Camera->SetPosition(0.0f, 0.0f, -10.0f);
	m_Camera->Render();   // 카메라가 안 움직이므로 한 번만 뷰 행렬 생성
	// 텍스처 셰이더
	m_TextureShader = new TextureShaderClass;

	result = m_TextureShader->Initialize(m_Direct3D->GetDevice(), hwnd);
	if(!result)
	{
		MessageBox(hwnd, L"Could not initialize the texture shader object.", L"Error", MB_OK);
		return false;
	}

	// 스프라이트 데이터 파일 (평면 구조라 파일명만 사용)
	strcpy_s(spriteFilename, "sprite_data_01.txt");

	m_Sprite = new SpriteClass;

	result = m_Sprite->Initialize(m_Direct3D->GetDevice(), m_Direct3D->GetDeviceContext(), screenWidth, screenHeight, spriteFilename, 50, 50);
	if(!result)
	{
		MessageBox(hwnd, L"Could not initialize the bitmap object.", L"Error", MB_OK);
		return false;
	}

	// 타이머 생성
	m_Timer = new TimerClass;
	result = m_Timer->Initialize();
	if(!result)
	{
		return false;
	}
	return result;
}

void ApplicationClass::Shutdown()
{
	if(m_Timer)
	{
		delete m_Timer;
		m_Timer = 0;
	}

	if(m_Sprite)
	{
		m_Sprite->Shutdown();
		delete m_Sprite;
		m_Sprite = 0;
	}

	if(m_TextureShader)
	{
		m_TextureShader->Shutdown();
		delete m_TextureShader;
		m_TextureShader = 0;
	}

	if(m_Camera)
	{
		delete m_Camera;
		m_Camera = 0;
	}

	if(m_Direct3D)
	{
		m_Direct3D->Shutdown();
		delete m_Direct3D;
		m_Direct3D = 0;
	}
}

bool ApplicationClass::Frame()
{
	float frameTime;

	m_Timer->Frame();
	frameTime = m_Timer->GetTime();

	m_Sprite->Update(frameTime);

	return Render();
}

bool ApplicationClass::Render()
{
	XMMATRIX worldMatrix, viewMatrix, orthoMatrix;
	bool result;

	m_Direct3D->BeginScene(0.0f, 0.0f, 0.0f, 1.0f);

	// 투영 행렬 대신 직교(ortho) 행렬을 가져옴
	m_Direct3D->GetWorldMatrix(worldMatrix);
	m_Camera->GetViewMatrix(viewMatrix);
	m_Direct3D->GetOrthoMatrix(orthoMatrix);

	// ① 2D 시작: Z버퍼 끄기
	m_Direct3D->TurnZBufferOff();

	// ② 비트맵 버퍼를 파이프라인에 올림
	result = m_Sprite->Render(m_Direct3D->GetDeviceContext());
	if(!result)
	{
		return false;
	}

	// ③ ortho 행렬로 그리기
	result = m_TextureShader->Render(m_Direct3D->GetDeviceContext(), m_Sprite->GetIndexCount(),
									 worldMatrix, viewMatrix, orthoMatrix, m_Sprite->GetTexture());
	if(!result)
	{
		return false;
	}

	// ④ 2D 끝: Z버퍼 다시 켜기
	m_Direct3D->TurnZBufferOn();

	m_Direct3D->EndScene();

	return result;
}
