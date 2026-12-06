#pragma once

#include <directxmath.h>
using namespace DirectX;

#include "textureclass.h"

class BitmapClass
{
private:
    // 2D 이미지는 위치 + 텍스처 좌표만 있으면 됨 (법선 없음)
    struct VertexType
    {
        XMFLOAT3 position;
        XMFLOAT2 texture;
    };
public:
    BitmapClass();
    BitmapClass(const BitmapClass& other);
    ~BitmapClass();

    bool Initialize(ID3D11Device* device, ID3D11DeviceContext* deviceContext, int screenWidth, int screenHeight, char* textureFilename, int renderX, int renderY);
    void Shutdown();
    bool Render(ID3D11DeviceContext* deviceContext);

    int GetIndexCount();
    ID3D11ShaderResourceView* GetTexture();

    void SetRenderLocation(int x, int y);

private:
    bool InitializeBuffers(ID3D11Device* device);
    void ShutdownBuffers();
    bool UpdateBuffers(ID3D11DeviceContext* deviceContext);
    void RenderBuffers(ID3D11DeviceContext* deviceContext);

    bool LoadTexture(ID3D11Device* device, ID3D11DeviceContext* deviceContext, char* filename);
    void ReleaseTexture();

private:
    ID3D11Buffer* m_vertexBuffer;
    ID3D11Buffer* m_indexBuffer;
    int m_vertexCount, m_indexCount;
    int m_screenWidth, m_screenHeight;   // 화면 크기
    int m_bitmapWidth, m_bitmapHeight;   // 이미지 크기(픽셀)
    int m_renderX, m_renderY;            // 그릴 위치
    int m_prevPosX, m_prevPosY;          // 마지막으로 그린 위치
    TextureClass* m_Texture;
};
