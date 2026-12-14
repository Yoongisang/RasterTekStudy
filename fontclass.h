#pragma once

#include <directxmath.h>
#include <fstream>
#include "textureclass.h"

using namespace DirectX;
using namespace std;

class FontClass
{
private:
    // font01.txt 한 줄 정보 (left/right: 텍스처 U 좌표, size: 픽셀 너비)
    struct FontType
    {
        float left, right;
        int size;
    };

    // TextClass의 VertexType과 반드시 같아야 함
    struct VertexType
    {
        XMFLOAT3 position;
        XMFLOAT2 texture;
    };

public:
    FontClass();
    FontClass(const FontClass& other);
    ~FontClass();

    bool Initialize(ID3D11Device* device, ID3D11DeviceContext* deviceContext, int fontChoice);
    void Shutdown();

    ID3D11ShaderResourceView* GetTexture();

    void BuildVertexArray(void* vertices, char* sentence, float drawX, float drawY);   // 문장 -> 정점 배열
    int GetSentencePixelLength(char* sentence);                     // 문장 픽셀 너비
    int GetFontHeight();                                   // 글자 높이

private:
    bool LoadFontData(char* filename);
    void ReleaseFontData();
    bool LoadTexture(ID3D11Device* device, ID3D11DeviceContext* deviceContext, char* filename);
    void ReleaseTexture();

private:
    FontType* m_Font;
    TextureClass* m_Texture;
    float m_fontHeight;
    int m_spaceSize;
    
};
