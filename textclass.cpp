#include "textclass.h"

TextClass::TextClass()
{
    m_vertexBuffer = 0;
    m_indexBuffer = 0;
}

TextClass::TextClass(const TextClass& other)
{
}

TextClass::~TextClass()
{
}

bool TextClass::Initialize(ID3D11Device* device, ID3D11DeviceContext* deviceContext, int screenWidth, int screenHeight,
    int maxLength, FontClass* Font, char* text, int positionX, int positionY, float red, float green, float blue)
{
    m_screenWidth = screenWidth;
    m_screenHeight = screenHeight;

    // 이 객체가 담을 수 있는 최대 글자 수
    m_maxLength = maxLength;

    return InitializeBuffers(device, deviceContext, Font, text, positionX, positionY, red, green, blue);
}

void TextClass::Shutdown()
{
    ShutdownBuffers();
}

void TextClass::Render(ID3D11DeviceContext* deviceContext)
{
    RenderBuffers(deviceContext);
}

int TextClass::GetIndexCount()
{
    return m_indexCount;
}

bool TextClass::UpdateText(ID3D11DeviceContext* deviceContext, FontClass* Font, char* text, int positionX,
    int positionY, float red, float green, float blue)
{
    int numLetters;
    VertexType* vertices;
    float drawX, drawY;
    HRESULT result;
    D3D11_MAPPED_SUBRESOURCE mappedResource;
    VertexType* verticesPtr;

    m_pixelColor = XMFLOAT4(red, green, blue, 1.0f);

    // 버퍼 크기보다 긴 문장이면 실패
    numLetters = (int)strlen(text);
    if(numLetters > m_maxLength) return false;

    vertices = new VertexType[m_vertexCount];
    memset(vertices, 0, (sizeof(VertexType) * m_vertexCount));

    // 화면 좌상단 기준 픽셀 좌표 -> 화면 중앙 원점 좌표로 변환
    drawX = (float)(((m_screenWidth / 2) * -1) + positionX);
    drawY = (float)((m_screenHeight / 2) - positionY);

    // FontClass가 정점 배열을 채워 줌
    Font->BuildVertexArray((void*)vertices, text, drawX, drawY);

    // DYNAMIC 버퍼에 복사
    result = deviceContext->Map(m_vertexBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedResource);
    if(FAILED(result)) return false;

    verticesPtr = (VertexType*)mappedResource.pData;
    memcpy(verticesPtr, (void*)vertices, (sizeof(VertexType) * m_vertexCount));

    deviceContext->Unmap(m_vertexBuffer, 0);

    delete [] vertices;
    vertices = 0;

    return true;
}

XMFLOAT4 TextClass::GetPixelColor()
{
    return m_pixelColor;
}

bool TextClass::InitializeBuffers(ID3D11Device* device, ID3D11DeviceContext* deviceContext, FontClass* Font, char* text,
    int positionX, int positionY, float red, float green, float blue)
{
    VertexType* vertices;
    unsigned long* indices;
    D3D11_BUFFER_DESC vertexBufferDesc, indexBufferDesc;
    D3D11_SUBRESOURCE_DATA vertexData, indexData;
    HRESULT result;

    // 글자당 정점 6개, 인덱스는 정점과 1:1
    m_vertexCount = 6 * m_maxLength;
    m_indexCount = m_vertexCount;

    vertices = new VertexType[m_vertexCount];
    indices = new unsigned long[m_indexCount];

    // 정점은 일단 0으로 채움 (실제 값은 UpdateText에서 채움)
    memset(vertices, 0, (sizeof(VertexType) * m_vertexCount));

    for(int i = 0; i < m_indexCount; i++)
    {
        indices[i] = i;
    }

    // 문장을 바꿀 수 있도록 DYNAMIC 정점 버퍼
    vertexBufferDesc.Usage = D3D11_USAGE_DYNAMIC;
    vertexBufferDesc.ByteWidth = sizeof(VertexType) * m_vertexCount;
    vertexBufferDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
    vertexBufferDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
    vertexBufferDesc.MiscFlags = 0;
    vertexBufferDesc.StructureByteStride = 0;

    vertexData.pSysMem = vertices;
    vertexData.SysMemPitch = 0;
    vertexData.SysMemSlicePitch = 0;

    result = device->CreateBuffer(&vertexBufferDesc, &vertexData, &m_vertexBuffer);
    if(FAILED(result)) return false;

    // 인덱스는 바뀌지 않으므로 DEFAULT
    indexBufferDesc.Usage = D3D11_USAGE_DEFAULT;
    indexBufferDesc.ByteWidth = sizeof(unsigned long) * m_indexCount;
    indexBufferDesc.BindFlags = D3D11_BIND_INDEX_BUFFER;
    indexBufferDesc.CPUAccessFlags = 0;
    indexBufferDesc.MiscFlags = 0;
    indexBufferDesc.StructureByteStride = 0;

    indexData.pSysMem = indices;
    indexData.SysMemPitch = 0;
    indexData.SysMemSlicePitch = 0;

    result = device->CreateBuffer(&indexBufferDesc, &indexData, &m_indexBuffer);
    if(FAILED(result)) return false;

    delete [] vertices;
    vertices = 0;

    delete [] indices;
    indices = 0;

    // 만든 버퍼에 실제 문장 데이터 채움
    return UpdateText(deviceContext, Font, text, positionX, positionY, red, green, blue);
}

void TextClass::ShutdownBuffers()
{
    if(m_indexBuffer)
    {
        m_indexBuffer->Release();
        m_indexBuffer = 0;
    }

    if(m_vertexBuffer)
    {
        m_vertexBuffer->Release();
        m_vertexBuffer = 0;
    }
}

void TextClass::RenderBuffers(ID3D11DeviceContext* deviceContext)
{
    unsigned int stride = sizeof(VertexType);
    unsigned int offset = 0;

    deviceContext->IASetVertexBuffers(0, 1, &m_vertexBuffer, &stride, &offset);
    deviceContext->IASetIndexBuffer(m_indexBuffer, DXGI_FORMAT_R32_UINT, 0);
    deviceContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
}
