#pragma once

#include "fontclass.h"

class TextClass
{
private:
    // FontClass의 VertexType과 반드시 같아야 함
    struct VertexType
    {
        XMFLOAT3 position;
        XMFLOAT2 texture;
    };

public:
    TextClass();
    TextClass(const TextClass& other);
    ~TextClass();

    // device, context, 화면너비, 화면높이, 최대글자수, 폰트, 문장, x, y, r, g, b
    bool Initialize(ID3D11Device* device, ID3D11DeviceContext* deviceContext, int screenWidth, int screenHeight, int maxLength,
                           FontClass* Font, char* text, int positionX, int positionY, float red, float green, float blue);
    void Shutdown();
    void Render(ID3D11DeviceContext* deviceContext);

    int GetIndexCount();

    bool UpdateText(ID3D11DeviceContext* deviceContext, FontClass* Font, char* text,
                           int positionX, int positionY, float red, float green, float blue);
    XMFLOAT4 GetPixelColor();

private:
    bool InitializeBuffers(ID3D11Device* device, ID3D11DeviceContext* deviceContext, FontClass* Font, char* text,
                                  int positionX, int positionY, float red, float green, float blue);
    void ShutdownBuffers();
    void RenderBuffers(ID3D11DeviceContext* deviceContext);

private:
    ID3D11Buffer *m_vertexBuffer, *m_indexBuffer;
    int m_screenWidth, m_screenHeight, m_maxLength, m_vertexCount, m_indexCount;
    XMFLOAT4 m_pixelColor;
    
};
