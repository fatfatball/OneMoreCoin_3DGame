#pragma once
#include <d3d12.h>
#include <dxgi1_6.h>
#include <d3dcompiler.h>
#include <vector>
#include "Barrier.h"
#include "GPUFence.h"
#include "Lighting.h"

#pragma comment(lib, "d3d12")
#pragma comment(lib, "dxgi")
#pragma comment(lib, "d3dcompiler.lib")

class DescriptorHeap {
public:
	ID3D12DescriptorHeap* heap;
	D3D12_CPU_DESCRIPTOR_HANDLE cpuHandle;
	D3D12_GPU_DESCRIPTOR_HANDLE gpuHandle;
	unsigned int incrementSize;
	int used;

	void Create(ID3D12Device5* device, int num) {
		D3D12_DESCRIPTOR_HEAP_DESC uavcbvHeapDesc = {};
		uavcbvHeapDesc.Type = D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV;
		uavcbvHeapDesc.NumDescriptors = num;
		uavcbvHeapDesc.Flags = D3D12_DESCRIPTOR_HEAP_FLAG_SHADER_VISIBLE;
		device->CreateDescriptorHeap(&uavcbvHeapDesc, IID_PPV_ARGS(&heap));
		cpuHandle = heap->GetCPUDescriptorHandleForHeapStart();
		gpuHandle = heap->GetGPUDescriptorHandleForHeapStart();
		incrementSize = device->GetDescriptorHandleIncrementSize(D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV);
		used = 0;
	}

	D3D12_CPU_DESCRIPTOR_HANDLE GetNextCPUHandle() {
		if (used > 0)
		{
			cpuHandle.ptr += incrementSize;
		}
		used++;
		return cpuHandle;
	}
};

class Core {
public:
	IDXGIAdapter1* adapter;
	ID3D12Device5* device;

	ID3D12CommandQueue* graphicsQueue;
	ID3D12CommandQueue* copyQueue;
	ID3D12CommandQueue* computeQueue;
	IDXGISwapChain3* swapchain;

	ID3D12CommandAllocator* graphicsCommandAllocator[2];
	ID3D12GraphicsCommandList4* graphicsCommandList[2];

	ID3D12DescriptorHeap* backBufferHeap;
	ID3D12Resource** backBuffers;
	GPUFence graphicsQueueFence[2];

	ID3D12DescriptorHeap* dsvHeap;
	ID3D12Resource* dsv;
	D3D12_CPU_DESCRIPTOR_HANDLE dsvHandle;

	D3D12_VIEWPORT viewport;
	D3D12_RECT scissorRect;

	ID3D12RootSignature* rootSignature;
	DescriptorHeap srvHeap;

	void Create(const HWND& hwnd, const int& width, const int& height);

	void ResetCommandList() {
		unsigned int frameIndex = swapchain->GetCurrentBackBufferIndex();
		graphicsCommandAllocator[frameIndex]->Reset();
		graphicsCommandList[frameIndex]->Reset(graphicsCommandAllocator[frameIndex], NULL);
	}

	ID3D12GraphicsCommandList4* GetCommandList() {
		unsigned int frameIndex = swapchain->GetCurrentBackBufferIndex();
		return graphicsCommandList[frameIndex];
	}

	void RunCommandList() {
		GetCommandList()->Close();
		ID3D12CommandList* lists[] = { GetCommandList() };
		graphicsQueue->ExecuteCommandLists(1, lists);
 	}

	void FlushGraphicsQueue() {
		graphicsQueueFence[0].Signal(graphicsQueue);
		graphicsQueueFence[0].Wait();
	}

	void BeginFrame();
	void FinishFrame();

	void BeginRenderPass() {
		GetCommandList()->RSSetViewports(1, &viewport);
		GetCommandList()->RSSetScissorRects(1, &scissorRect);
		GetCommandList()->SetGraphicsRootSignature(rootSignature);
		GetCommandList()->SetDescriptorHeaps(1, &srvHeap.heap);
	}

	// upload to vram
	void UploadResource(ID3D12Resource* dstResource, const void* data, unsigned int size,
		D3D12_RESOURCE_STATES targetState, D3D12_PLACED_SUBRESOURCE_FOOTPRINT* texFootprint = NULL);

	int FrameIndex() {
		return swapchain->GetCurrentBackBufferIndex();
	}

	void SetLighting(const LightingConstants& constants);

	void CleanUp();
};

// The Timer class provides high-resolution timing functionality
class Timer
{
private:
	LARGE_INTEGER freq;   // Frequency of the performance counter
	LARGE_INTEGER start;  // Starting time

public:
	// Constructor that initializes the frequency
	Timer()
	{
		QueryPerformanceFrequency(&freq);
		reset();
	}

	// Resets the timer
	void reset()
	{
		QueryPerformanceCounter(&start);
	}

	// Returns the elapsed time since the last reset in seconds. Note this should only be called once per frame as it resets the timer.
	float dt()
	{
		LARGE_INTEGER cur;
		QueryPerformanceCounter(&cur);
		float value = static_cast<float>(cur.QuadPart - start.QuadPart) / freq.QuadPart;
		reset();
		return value;
	}
};