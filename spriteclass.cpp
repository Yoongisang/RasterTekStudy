#include "spriteclass.h"

SpriteClass::SpriteClass()
{
    m_vertexBuffer = 0;
    m_indexBuffer = 0;
    m_Textures = 0;
}

SpriteClass::SpriteClass(const SpriteClass& other)
{
}

SpriteClass::~SpriteClass()
{
}

bool SpriteClass::Initialize(ID3D11Device* device, ID3D11DeviceContext* deviceContext, int screenWidth,
    int screenHeight, char* spriteFilename, int renderX, int renderY)
{
    bool result;

    m_screenWidth = screenWidth;
    m_screenHeight = screenHeight;
    m_renderX = renderX;
    m_renderY = renderY;

    // 누적 시간 초기화
    m_frameTime = 0;

    result = InitializeBuffers(device);
    if(!result) return false;

    // 스프라이트 정의 파일을 읽어 텍스처 배열 로드
    result = LoadTextures(device, deviceContext, spriteFilename);
    if(!result) return false;

    return true;
}

void SpriteClass::Shutdown()
{
    ReleaseTextures();
    ShutdownBuffers();
}

bool SpriteClass::Render(ID3D11DeviceContext* deviceContext)
{
    bool result = UpdateBuffers(deviceContext);
    if(!result) return false;

    RenderBuffers(deviceContext);
    return true;
}

void SpriteClass::Update(float frameTime)
{
    m_frameTime += frameTime;

    if(m_frameTime >= m_cycleTime)
    {
        m_frameTime -= m_cycleTime;   // 0으로 리셋하지 않고 초과분 유지
        m_currentTexture++;

        if(m_currentTexture == m_textureCount)
        {
            m_currentTexture = 0;
        }
    }
}

int SpriteClass::GetIndexCount()
{
    return m_indexCount;
}

ID3D11ShaderResourceView* SpriteClass::GetTexture()
{
    return m_Textures[m_currentTexture].GetTexture();
}

void SpriteClass::SetRenderLocation(int x, int y)
{
    m_renderX = x;
    m_renderY = y;
}

bool SpriteClass::InitializeBuffers(ID3D11Device* device)
{
    VertexType* vertices;
    unsigned long* indices;
    D3D11_BUFFER_DESC vertexBufferDesc, indexBufferDesc;
    D3D11_SUBRESOURCE_DATA vertexData, indexData;
    HRESULT result;
    int i;

    // -1로 두면 첫 프레임에 무조건 UpdateBuffers가 실행됨
    m_prevPosX = -1;
    m_prevPosY = -1;

    // 삼각형 2개 = 정점 6개
    m_vertexCount = 6;
    m_indexCount = m_vertexCount;

    vertices = new VertexType[m_vertexCount];
    indices = new unsigned long[m_indexCount];

    // 정점은 일단 0으로 (실제 값은 UpdateBuffers에서 채움)
    memset(vertices, 0, (sizeof(VertexType) * m_vertexCount));

    for(i = 0; i < m_indexCount; i++)
    {
        indices[i] = i;
    }

    // ★ 동적 정점 버퍼: DYNAMIC + CPU 쓰기 허용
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
    if(FAILED(result))
    {
        return false;
    }

    // 인덱스는 항상 0~5로 같으므로 정적 버퍼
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
    if(FAILED(result))
    {
        return false;
    }

    // ⚠️ new [] 로 만든 배열은 delete [] 로 해제
    delete [] vertices;
    vertices = 0;

    delete [] indices;
    indices = 0;

    return true;
}

void SpriteClass::ShutdownBuffers()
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

bool SpriteClass::UpdateBuffers(ID3D11DeviceContext* deviceContext)
{
    float left, right, top, bottom;
    VertexType* vertices;
    D3D11_MAPPED_SUBRESOURCE mappedResource;
    VertexType* dataPtr;
    HRESULT result;

    // 위치가 그대로면 갱신할 필요 없음
    if((m_prevPosX == m_renderX) && (m_prevPosY == m_renderY))
    {
        return true;
    }

    // 새 위치 기록
    m_prevPosX = m_renderX;
    m_prevPosY = m_renderY;

    vertices = new VertexType[m_vertexCount];

    // 픽셀 좌표 → 화면 중심 기준 좌표로 변환
    left = (float)((m_screenWidth / 2) * -1) + (float)m_renderX;
    right = left + (float)m_bitmapWidth;
    top = (float)(m_screenHeight / 2) - (float)m_renderY;
    bottom = top - (float)m_bitmapHeight;

    // 첫 번째 삼각형 (시계 방향)
    vertices[0].position = XMFLOAT3(left, top, 0.0f);      // 왼쪽 위
    vertices[0].texture = XMFLOAT2(0.0f, 0.0f);

    vertices[1].position = XMFLOAT3(right, bottom, 0.0f);  // 오른쪽 아래
    vertices[1].texture = XMFLOAT2(1.0f, 1.0f);

    vertices[2].position = XMFLOAT3(left, bottom, 0.0f);   // 왼쪽 아래
    vertices[2].texture = XMFLOAT2(0.0f, 1.0f);

    // 두 번째 삼각형
    vertices[3].position = XMFLOAT3(left, top, 0.0f);      // 왼쪽 위
    vertices[3].texture = XMFLOAT2(0.0f, 0.0f);

    vertices[4].position = XMFLOAT3(right, top, 0.0f);     // 오른쪽 위
    vertices[4].texture = XMFLOAT2(1.0f, 0.0f);

    vertices[5].position = XMFLOAT3(right, bottom, 0.0f);  // 오른쪽 아래
    vertices[5].texture = XMFLOAT2(1.0f, 1.0f);

    // 정점 버퍼 잠금 → 복사 → 해제
    result = deviceContext->Map(m_vertexBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedResource);
    if(FAILED(result))
    {
        delete [] vertices;
        return false;
    }

    dataPtr = (VertexType*)mappedResource.pData;
    memcpy(dataPtr, (void*)vertices, (sizeof(VertexType) * m_vertexCount));

    deviceContext->Unmap(m_vertexBuffer, 0);
    dataPtr = 0;

    delete [] vertices;
    vertices = 0;

    return true;
}

void SpriteClass::RenderBuffers(ID3D11DeviceContext* deviceContext)
{
    unsigned int stride;
    unsigned int offset;

    stride = sizeof(VertexType);
    offset = 0;

    deviceContext->IASetVertexBuffers(0, 1, &m_vertexBuffer, &stride, &offset);
    deviceContext->IASetIndexBuffer(m_indexBuffer, DXGI_FORMAT_R32_UINT, 0);
    deviceContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
}

bool SpriteClass::LoadTextures(ID3D11Device* device, ID3D11DeviceContext* deviceContext, char* filename)
{
    char textureFilename[128];
    ifstream fin;
    int i, j;
    char input;
    bool result;

    fin.open(filename);
    if(fin.fail()) return false;

    // 텍스처 개수 읽고 배열 생성
    fin >> m_textureCount;
    m_Textures = new TextureClass[m_textureCount];

    // 첫 줄의 나머지(줄바꿈) 건너뜀
    fin.get(input);

    // 파일명을 한 줄씩 읽어 텍스처 로드
    for(i = 0; i < m_textureCount; i++)
    {
        j = 0;
        fin.get(input);
        while(input != '\n')
        {
            textureFilename[j] = input;
            j++;
            fin.get(input);
        }
        textureFilename[j] = '\0';

        result = m_Textures[i].Initialize(device, deviceContext, textureFilename);
        if(!result) return false;
    }

    // 전환 간격(ms)을 초 단위로 변환
    fin >> m_cycleTime;
    m_cycleTime = m_cycleTime * 0.001f;

    fin.close();

    // 첫 텍스처 크기를 스프라이트 크기로 사용
    m_bitmapWidth = m_Textures[0].GetWidth();
    m_bitmapHeight = m_Textures[0].GetHeight();

    m_currentTexture = 0;
    return true;
}

void SpriteClass::ReleaseTextures()
{
    if(m_Textures)
    {
        for(int i = 0; i < m_textureCount; i++)
        {
            m_Textures[i].Shutdown();
        }
        delete [] m_Textures;
        m_Textures = 0;
    }
}
