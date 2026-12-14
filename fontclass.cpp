#include "fontclass.h"

FontClass::FontClass()
{
    m_Font = 0;
    m_Texture = 0;
}

FontClass::FontClass(const FontClass& other)
{
}

FontClass::~FontClass()
{
}

bool FontClass::Initialize(ID3D11Device* device, ID3D11DeviceContext* deviceContext, int fontChoice)
{
    char fontFilename[128];
    char fontTextureFilename[128];
    bool result;

    // 폰트 추가 시 case만 늘리면 됨. 잘못된 값이면 0번 폰트 사용
    switch(fontChoice)
    {
    case 0:
    default:
        {
            strcpy_s(fontFilename, "font01.txt");
            strcpy_s(fontTextureFilename, "font01.tga");
            m_fontHeight = 32.0f;
            m_spaceSize = 3;
            break;
        }
    }

    result = LoadFontData(fontFilename);
    if(!result) return false;

    result = LoadTexture(device, deviceContext, fontTextureFilename);
    if(!result) return false;

    return true;
}

void FontClass::Shutdown()
{
    ReleaseTexture();
    ReleaseFontData();
}

ID3D11ShaderResourceView* FontClass::GetTexture()
{
    return m_Texture->GetTexture();
}

void FontClass::BuildVertexArray(void* vertices, char* sentence, float drawX, float drawY)
{
    VertexType* vertexPtr;
    int numLetters, index, i, letter;

    vertexPtr = (VertexType*)vertices;
    numLetters = (int)strlen(sentence);
    index = 0;

    for(i = 0; i < numLetters; i++)
    {
        // 아스키 32(공백)가 배열 0번이므로 32를 뺌
        letter = ((int)sentence[i]) - 32;

        // 공백은 그리지 않고 m_spaceSize만큼 이동
        if(letter == 0)
        {
            drawX = drawX + m_spaceSize;
        }
        else
        {
            // 첫 번째 삼각형
            vertexPtr[index].position = XMFLOAT3(drawX, drawY, 0.0f);  // 좌상단
            vertexPtr[index].texture = XMFLOAT2(m_Font[letter].left, 0.0f);
            index++;

            vertexPtr[index].position = XMFLOAT3((drawX + m_Font[letter].size), (drawY - m_fontHeight), 0.0f);  // 우하단
            vertexPtr[index].texture = XMFLOAT2(m_Font[letter].right, 1.0f);
            index++;

            vertexPtr[index].position = XMFLOAT3(drawX, (drawY - m_fontHeight), 0.0f);  // 좌하단
            vertexPtr[index].texture = XMFLOAT2(m_Font[letter].left, 1.0f);
            index++;

            // 두 번째 삼각형
            vertexPtr[index].position = XMFLOAT3(drawX, drawY, 0.0f);  // 좌상단
            vertexPtr[index].texture = XMFLOAT2(m_Font[letter].left, 0.0f);
            index++;

            vertexPtr[index].position = XMFLOAT3(drawX + m_Font[letter].size, drawY, 0.0f);  // 우상단
            vertexPtr[index].texture = XMFLOAT2(m_Font[letter].right, 0.0f);
            index++;

            vertexPtr[index].position = XMFLOAT3((drawX + m_Font[letter].size), (drawY - m_fontHeight), 0.0f);  // 우하단
            vertexPtr[index].texture = XMFLOAT2(m_Font[letter].right, 1.0f);
            index++;

            // 다음 글자 위치 = 글자 너비 + 1픽셀 간격
            drawX = drawX + m_Font[letter].size + 1.0f;
        }
    }
}

int FontClass::GetSentencePixelLength(char* sentence)
{
    int pixelLength = 0;
    int numLetters = (int)strlen(sentence);

    for(int i = 0; i < numLetters; i++)
    {
        int letter = ((int)sentence[i]) - 32;

        if(letter == 0) pixelLength += m_spaceSize;
        else            pixelLength += (m_Font[letter].size + 1);
    }

    return pixelLength;
}

int FontClass::GetFontHeight()
{
    return (int)m_fontHeight;
}

bool FontClass::LoadFontData(char* filename)
{
    ifstream fin;
    int i;
    char temp;

    // 텍스처의 글자 수만큼(95개) 배열 생성
    m_Font = new FontType[95];

    fin.open(filename);
    if(fin.fail()) return false;

    for(i = 0; i < 95; i++)
    {
        // 아스키 코드 값 건너뜀
        fin.get(temp);
        while(temp != ' ') fin.get(temp);

        // 문자 자체 건너뜀
        fin.get(temp);
        while(temp != ' ') fin.get(temp);

        // 필요한 값 3개만 읽음
        fin >> m_Font[i].left;
        fin >> m_Font[i].right;
        fin >> m_Font[i].size;
    }

    fin.close();
    return true;
}

void FontClass::ReleaseFontData()
{
    if(m_Font)
    {
        delete [] m_Font;
        m_Font = 0;
    }
}

bool FontClass::LoadTexture(ID3D11Device* device, ID3D11DeviceContext* deviceContext, char* filename)
{
    m_Texture = new TextureClass;
    return m_Texture->Initialize(device, deviceContext, filename);
}

void FontClass::ReleaseTexture()
{
    if(m_Texture)
    {
        m_Texture->Shutdown();
        delete m_Texture;
        m_Texture = 0;
    }
}
