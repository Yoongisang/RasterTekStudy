#pragma once

#include <directxmath.h>
#include <fstream>
#include "textureclass.h"

using namespace DirectX;
using namespace std;

class SpriteClass
{
private:
    struct VertexType
    {
        XMFLOAT3 position;
        XMFLOAT2 texture;
    };

public:
    SpriteClass();
    SpriteClass(const SpriteClass& other);
    ~SpriteClass();
    
    bool Initialize(ID3D11Device* device, ID3D11DeviceContext* deviceContext,
                             int screenWidth, int screenHeight, char* spriteFilename, int renderX, int renderY);
    void Shutdown();
    bool Render(ID3D11DeviceContext* deviceContext);

    void Update(float frameTime);   // 매 프레임 경과 시간 전달 (신규)

    int GetIndexCount();
    ID3D11ShaderResourceView* GetTexture();

    void SetRenderLocation(int x, int y);

private:
    bool InitializeBuffers(ID3D11Device* device);
    void ShutdownBuffers();
    bool UpdateBuffers(ID3D11DeviceContext* deviceContext);
    void RenderBuffers(ID3D11DeviceContext* deviceContext);

    bool LoadTextures(ID3D11Device* device, ID3D11DeviceContext* deviceContext, char* filename);
    void ReleaseTextures();

private:
    ID3D11Buffer *m_vertexBuffer, *m_indexBuffer;
    int m_vertexCount, m_indexCount, m_screenWidth, m_screenHeight;
    int m_bitmapWidth, m_bitmapHeight, m_renderX, m_renderY, m_prevPosX, m_prevPosY;
    TextureClass* m_Textures;          // 텍스처 배열 (신규)
    float m_frameTime, m_cycleTime;    // 누적 시간, 전환 간격(초) (신규)
    int m_currentTexture, m_textureCount;
};
