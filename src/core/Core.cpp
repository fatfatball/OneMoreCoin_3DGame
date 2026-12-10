#include "Core.h"

extern "C" {
	_declspec(dllexport) DWORD NvOptimusEnablement = 0x00000001;
}

void Core::Create(const HWND& hwnd, const int& width, const int& height) {
	//ID3D12Debug1* debug;
	//D3D12GetDebugInterface(IID_PPV_ARGS(&debug));
	//debug->EnableDebugLayer();
	//debug->Release();

	IDXGIAdapter1* adapteref;
	std::vector<IDXGIAdapter1*> adapters;
	IDXGIFactory6* factory = NULL;
	CreateDXGIFactory(__uuidof(IDXGIFactory6), (void**)&factory);
	int i = 0;
	while (factory->EnumAdapters1(i, &adapteref) != DXGI_ERROR_NOT_FOUND) {
		adapters.push_back(adapteref);
		i++;
	}
	// find the best adapter
	long long maxVideoMemory = 0;
	int useAdapterIndex = 0;
	for (int i = 0; i < adapters.size(); ++i) {
		DXGI_ADAPTER_DESC desc;
		adapters[i]->GetDesc(&desc);
		if (desc.DedicatedVideoMemory > maxVideoMemory) {
			maxVideoMemory = desc.DedicatedVideoMemory;
			useAdapterIndex = i;
		}
	}
	adapter = adapters[useAdapterIndex];

	D3D12CreateDevice(adapter, D3D_FEATURE_LEVEL_12_1, IID_PPV_ARGS(&device));

	D3D12_COMMAND_QUEUE_DESC graphicsQueueDesc = {};
	graphicsQueueDesc.Type = D3D12_COMMAND_LIST_TYPE_DIRECT;
	device->CreateCommandQueue(&graphicsQueueDesc, IID_PPV_ARGS(&graphicsQueue));
	D3D12_COMMAND_QUEUE_DESC copyQueueDesc = {};
	copyQueueDesc.Type = D3D12_COMMAND_LIST_TYPE_COPY;
	device->CreateCommandQueue(&copyQueueDesc, IID_PPV_ARGS(&copyQueue));
	D3D12_COMMAND_QUEUE_DESC computeQueueDesc = {};
	computeQueueDesc.Type = D3D12_COMMAND_LIST_TYPE_COMPUTE;
	device->CreateCommandQueue(&computeQueueDesc, IID_PPV_ARGS(&computeQueue));

	DXGI_SWAP_CHAIN_DESC1 scDesc = {};
	scDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
	scDesc.Width = width;
	scDesc.Height = height;
	scDesc.SampleDesc.Count = 1;
	scDesc.SampleDesc.Quality = 0;
	scDesc.BufferCount = 2;
	scDesc.SwapEffect = DXGI_SWAP_EFFECT_FLIP_DISCARD;

	IDXGISwapChain1* swapChain1;
	factory->CreateSwapChainForHwnd(graphicsQueue, hwnd, &scDesc, NULL, NULL, &swapChain1);
	swapChain1->QueryInterface(&swapchain);
	swapChain1->Release();
	factory->Release();

	device->CreateCommandAllocator(D3D12_COMMAND_LIST_TYPE_DIRECT, IID_PPV_ARGS(&graphicsCommandAllocator[0]));
	device->CreateCommandList1(0, D3D12_COMMAND_LIST_TYPE_DIRECT, D3D12_COMMAND_LIST_FLAG_NONE, IID_PPV_ARGS(&graphicsCommandList[0]));
	device->CreateCommandAllocator(D3D12_COMMAND_LIST_TYPE_DIRECT, IID_PPV_ARGS(&graphicsCommandAllocator[1]));
	device->CreateCommandList1(0, D3D12_COMMAND_LIST_TYPE_DIRECT, D3D12_COMMAND_LIST_FLAG_NONE, IID_PPV_ARGS(&graphicsCommandList[1]));

	D3D12_DESCRIPTOR_HEAP_DESC renderTargetViewHeapDesc = {};
	renderTargetViewHeapDesc.NumDescriptors = scDesc.BufferCount;
	renderTargetViewHeapDesc.Type = D3D12_DESCRIPTOR_HEAP_TYPE_RTV;
	device->CreateDescriptorHeap(&renderTargetViewHeapDesc, IID_PPV_ARGS(&backBufferHeap));

	backBuffers = new ID3D12Resource * [scDesc.BufferCount];
	D3D12_CPU_DESCRIPTOR_HANDLE renderTargetViewHandle = backBufferHeap->GetCPUDescriptorHandleForHeapStart();
	unsigned int renderTargetViewDescriptorSize = device->GetDescriptorHandleIncrementSize(D3D12_DESCRIPTOR_HEAP_TYPE_RTV);
	for (unsigned int i = 0; i < 2; ++i) {
		swapchain->GetBuffer(i, IID_PPV_ARGS(&backBuffers[i]));
		D3D12_RENDER_TARGET_VIEW_DESC rtvDesc = {};
		rtvDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
		rtvDesc.ViewDimension = D3D12_RTV_DIMENSION_TEXTURE2D;
		device->CreateRenderTargetView(backBuffers[i], &rtvDesc, renderTargetViewHandle);
		renderTargetViewHandle.ptr += renderTargetViewDescriptorSize;
	}

	graphicsQueueFence[0].Create(device);
	graphicsQueueFence[1].Create(device);

	D3D12_DESCRIPTOR_HEAP_DESC dsvHeapDesc;
	memset(&dsvHeapDesc, 0, sizeof(D3D12_DESCRIPTOR_HEAP_DESC));
	dsvHeapDesc.NumDescriptors = 1;
	dsvHeapDesc.Type = D3D12_DESCRIPTOR_HEAP_TYPE_DSV;
	dsvHeapDesc.Flags = D3D12_DESCRIPTOR_HEAP_FLAG_NONE;
	device->CreateDescriptorHeap(&dsvHeapDesc, IID_PPV_ARGS(&dsvHeap));
	dsvHandle = dsvHeap->GetCPUDescriptorHandleForHeapStart();

	D3D12_DEPTH_STENCIL_VIEW_DESC depthStencilDesc = {};
	depthStencilDesc.Format = DXGI_FORMAT_D32_FLOAT;
	depthStencilDesc.ViewDimension = D3D12_DSV_DIMENSION_TEXTURE2D;
	depthStencilDesc.Flags = D3D12_DSV_FLAG_NONE;
	D3D12_CLEAR_VALUE depthClearValue = {};
	depthClearValue.Format = DXGI_FORMAT_D32_FLOAT;
	depthClearValue.DepthStencil.Depth = 1.0f;
	depthClearValue.DepthStencil.Stencil = 0;
	D3D12_HEAP_PROPERTIES heapprops = {};
	heapprops.Type = D3D12_HEAP_TYPE_DEFAULT;
	heapprops.CreationNodeMask = 1;
	heapprops.VisibleNodeMask = 1;
	D3D12_RESOURCE_DESC dsvDesc = {};
	dsvDesc.Format = DXGI_FORMAT_D32_FLOAT;
	dsvDesc.Width = width;
	dsvDesc.Height = height;
	dsvDesc.Dimension = D3D12_RESOURCE_DIMENSION_TEXTURE2D;
	dsvDesc.DepthOrArraySize = 1;
	dsvDesc.MipLevels = 1;
	dsvDesc.SampleDesc.Count = 1;
	dsvDesc.SampleDesc.Quality = 0;
	dsvDesc.Flags = D3D12_RESOURCE_FLAG_ALLOW_DEPTH_STENCIL;
	dsvDesc.Layout = D3D12_TEXTURE_LAYOUT_UNKNOWN;

	device->CreateCommittedResource(&heapprops, D3D12_HEAP_FLAG_NONE, &dsvDesc,
		D3D12_RESOURCE_STATE_DEPTH_WRITE, &depthClearValue, IID_PPV_ARGS(&dsv));
	device->CreateDepthStencilView(dsv, &depthStencilDesc, dsvHandle);

	viewport.TopLeftX = 0;
	viewport.TopLeftY = 0;
	viewport.Width = (float)width;
	viewport.Height = (float)height;
	viewport.MinDepth = 0;
	viewport.MaxDepth = 1.f;
	scissorRect.left = 0;
	scissorRect.top = 0;
	scissorRect.right = width;
	scissorRect.bottom = height;

	// shader constant buffer b0
	std::vector <D3D12_ROOT_PARAMETER> parameters;
	D3D12_ROOT_PARAMETER rootParameterCBVS;
	rootParameterCBVS.ParameterType = D3D12_ROOT_PARAMETER_TYPE_CBV;
	rootParameterCBVS.Descriptor.ShaderRegister = 0; // Register(b0)
	rootParameterCBVS.Descriptor.RegisterSpace = 0;
	rootParameterCBVS.ShaderVisibility = D3D12_SHADER_VISIBILITY_VERTEX;
	parameters.push_back(rootParameterCBVS);
	D3D12_ROOT_PARAMETER rootParameterCBPS;
	rootParameterCBPS.ParameterType = D3D12_ROOT_PARAMETER_TYPE_CBV;
	rootParameterCBPS.Descriptor.ShaderRegister = 0; // Register(b0)
	rootParameterCBPS.Descriptor.RegisterSpace = 0;
	rootParameterCBPS.ShaderVisibility = D3D12_SHADER_VISIBILITY_PIXEL;
	parameters.push_back(rootParameterCBPS);

	// texture descriptor heap t0-t7
	D3D12_DESCRIPTOR_RANGE srvRange = {};
	srvRange.RangeType = D3D12_DESCRIPTOR_RANGE_TYPE_SRV;
	srvRange.NumDescriptors = 8; // number of SRVs (t0 –t7)
	srvRange.BaseShaderRegister = 0; // starting at t0
	srvRange.RegisterSpace = 0;
	srvRange.OffsetInDescriptorsFromTableStart = D3D12_DESCRIPTOR_RANGE_OFFSET_APPEND;
	D3D12_ROOT_PARAMETER rootParameterTex;
	rootParameterTex.ParameterType = D3D12_ROOT_PARAMETER_TYPE_DESCRIPTOR_TABLE;
	rootParameterTex.DescriptorTable.NumDescriptorRanges = 1;
	rootParameterTex.DescriptorTable.pDescriptorRanges = &srvRange;
	rootParameterTex.ShaderVisibility = D3D12_SHADER_VISIBILITY_PIXEL;
	parameters.push_back(rootParameterTex);

	// lightning params
	D3D12_ROOT_PARAMETER rootParameterLighting;
	rootParameterLighting.ParameterType = D3D12_ROOT_PARAMETER_TYPE_32BIT_CONSTANTS;
	rootParameterLighting.Descriptor.ShaderRegister = 1; // Register(b1)
	rootParameterLighting.Descriptor.RegisterSpace = 0;
	rootParameterLighting.Constants.Num32BitValues = 12;
	rootParameterLighting.ShaderVisibility = D3D12_SHADER_VISIBILITY_PIXEL;
	parameters.push_back(rootParameterLighting);

	// texture sampler descriptor heap s0
	D3D12_STATIC_SAMPLER_DESC staticSampler = {};
	staticSampler.Filter = D3D12_FILTER_MIN_MAG_MIP_LINEAR;
	staticSampler.AddressU = D3D12_TEXTURE_ADDRESS_MODE_WRAP;
	staticSampler.AddressV = D3D12_TEXTURE_ADDRESS_MODE_WRAP;
	staticSampler.AddressW = D3D12_TEXTURE_ADDRESS_MODE_WRAP;
	staticSampler.MipLODBias = 0;
	staticSampler.MaxAnisotropy = 1;
	staticSampler.ComparisonFunc = D3D12_COMPARISON_FUNC_ALWAYS;
	staticSampler.BorderColor = D3D12_STATIC_BORDER_COLOR_OPAQUE_BLACK;
	staticSampler.MinLOD = 0.0f;
	staticSampler.MaxLOD = D3D12_FLOAT32_MAX;
	staticSampler.ShaderRegister = 0;
	staticSampler.RegisterSpace = 0;
	staticSampler.ShaderVisibility = D3D12_SHADER_VISIBILITY_ALL;

	D3D12_ROOT_SIGNATURE_DESC desc = {};
	desc.NumParameters = parameters.size();
	desc.pParameters = &parameters[0];
	desc.Flags = D3D12_ROOT_SIGNATURE_FLAG_ALLOW_INPUT_ASSEMBLER_INPUT_LAYOUT;
	desc.NumStaticSamplers = 1;
	desc.pStaticSamplers = &staticSampler;

	ID3DBlob* serialized;
	ID3DBlob* error;
	D3D12SerializeRootSignature(&desc, D3D_ROOT_SIGNATURE_VERSION_1, &serialized, &error);
	device->CreateRootSignature(0, serialized->GetBufferPointer(),
		serialized->GetBufferSize(), IID_PPV_ARGS(&rootSignature));
	serialized->Release();

	srvHeap.Create(device, 16384);
}

void Core::BeginFrame() {
	unsigned int frameIndex = swapchain->GetCurrentBackBufferIndex();
	graphicsQueueFence[frameIndex].Wait();
	D3D12_CPU_DESCRIPTOR_HANDLE renderTargetViewHandle =
		backBufferHeap->GetCPUDescriptorHandleForHeapStart();
	unsigned int renderTargetViewDescriptorSize = device->GetDescriptorHandleIncrementSize(D3D12_DESCRIPTOR_HEAP_TYPE_RTV);
	renderTargetViewHandle.ptr += frameIndex * renderTargetViewDescriptorSize;
	ResetCommandList();
	Barrier::Add(backBuffers[frameIndex], D3D12_RESOURCE_STATE_PRESENT,
		D3D12_RESOURCE_STATE_RENDER_TARGET, GetCommandList());
	GetCommandList()->OMSetRenderTargets(1, &renderTargetViewHandle, FALSE, &dsvHandle);
	float color[4];
	color[0] = 0; color[1] = 0; color[2] = 1.0; color[3] = 1.0;
	GetCommandList()->ClearRenderTargetView(renderTargetViewHandle, color, 0, NULL);
	GetCommandList()->ClearDepthStencilView(dsvHandle, D3D12_CLEAR_FLAG_DEPTH, 1.0f, 0, 0, NULL);
}

void Core::FinishFrame() {
	unsigned int frameIndex = swapchain->GetCurrentBackBufferIndex();
	Barrier::Add(backBuffers[frameIndex], D3D12_RESOURCE_STATE_RENDER_TARGET,
		D3D12_RESOURCE_STATE_PRESENT, GetCommandList());
	RunCommandList();
	graphicsQueueFence[frameIndex].Signal(graphicsQueue);
	swapchain->Present(1, 0);
}

void Core::UploadResource(ID3D12Resource* dstResource, const void* data, unsigned int size,
	D3D12_RESOURCE_STATES targetState, D3D12_PLACED_SUBRESOURCE_FOOTPRINT* texFootprint) {
	// a memory pool would be more efficient. this is the simple way.
	ID3D12Resource* uploadBuffer;
	D3D12_HEAP_PROPERTIES heapProps = {};
	heapProps.Type = D3D12_HEAP_TYPE_UPLOAD;
	D3D12_RESOURCE_DESC bufferDesc = {};
	bufferDesc.Dimension = D3D12_RESOURCE_DIMENSION_BUFFER;
	bufferDesc.Width = size;
	bufferDesc.Height = 1;
	bufferDesc.DepthOrArraySize = 1;
	bufferDesc.MipLevels = 1;
	bufferDesc.SampleDesc.Count = 1;
	bufferDesc.Layout = D3D12_TEXTURE_LAYOUT_ROW_MAJOR;
	device->CreateCommittedResource(&heapProps, D3D12_HEAP_FLAG_NONE, &bufferDesc,
		D3D12_RESOURCE_STATE_GENERIC_READ, NULL, IID_PPV_ARGS(&uploadBuffer));

	void* mappeddata = NULL;
	uploadBuffer->Map(0, NULL, &mappeddata);
	memcpy(mappeddata, data, size);
	uploadBuffer->Unmap(0, NULL); // finished. some constant memory would not be unmapped

	ResetCommandList();
	if (texFootprint != NULL) {
		D3D12_TEXTURE_COPY_LOCATION src = {};
		src.pResource = uploadBuffer;
		src.Type = D3D12_TEXTURE_COPY_TYPE_PLACED_FOOTPRINT;
		src.PlacedFootprint = *texFootprint;
		D3D12_TEXTURE_COPY_LOCATION dst = {};
		dst.pResource = dstResource;
		dst.Type = D3D12_TEXTURE_COPY_TYPE_SUBRESOURCE_INDEX;
		dst.SubresourceIndex = 0;
		GetCommandList()->CopyTextureRegion(&dst, 0, 0, 0, &src, NULL);
	}
	else {
		GetCommandList()->CopyBufferRegion(dstResource, 0, uploadBuffer, 0, size);
	}

	Barrier::Add(dstResource, D3D12_RESOURCE_STATE_COPY_DEST, targetState, GetCommandList());
	RunCommandList();
	FlushGraphicsQueue();
	uploadBuffer->Release();
}

void Core::SetLighting(const LightingConstants& constants) {
	GetCommandList()->SetGraphicsRoot32BitConstants(3, 12, &constants, 0);
}

void Core::CleanUp() {
	if (rootSignature) {
		rootSignature->Release();
		rootSignature = nullptr;
	}

	if (dsv) {
		dsv->Release();
		dsv = nullptr;
	}

	if (dsvHeap) {
		dsvHeap->Release();
		dsvHeap = nullptr;
	}

	if (backBuffers) {
		if (backBuffers[0]) {
			backBuffers[0]->Release();
			backBuffers[0] = nullptr;
		}
		if (backBuffers[1]) {
			backBuffers[1]->Release();
			backBuffers[1] = nullptr;
		}
		delete[] backBuffers;
		backBuffers = nullptr;
	}

	for (int i = 0; i < 2; ++i) {
		if (graphicsCommandList[i]) {
			graphicsCommandList[i]->Release();
			graphicsCommandList[i] = nullptr;
		}
		if (graphicsCommandAllocator[i]) {
			graphicsCommandAllocator[i]->Release();
			graphicsCommandAllocator[i] = nullptr;
		}
		graphicsQueueFence[i].Release();
	}

	if (swapchain) {
		swapchain->Release();
		swapchain = nullptr;
	}

	if (graphicsQueue) {
		graphicsQueue->Release();
		graphicsQueue = nullptr;
	}

	if (copyQueue) {
		copyQueue->Release();
		copyQueue = nullptr;
	}

	if (computeQueue) {
		computeQueue->Release();
		computeQueue = nullptr;
	}

	if (device) {
		device->Release();
		device = nullptr;
	}

	if (adapter) {
		adapter->Release();
		adapter = nullptr;
	}

	if (srvHeap.heap) {
		srvHeap.heap->Release();
		srvHeap.heap = nullptr;
	}

	if (backBufferHeap) {
		backBufferHeap->Release();
		backBufferHeap = nullptr;
	}
}
