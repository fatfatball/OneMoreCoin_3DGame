#pragma once
#include <d3d12.h>
#include <dxgi1_6.h>
#include <d3dcompiler.h>

#pragma comment(lib, "d3d12")
#pragma comment(lib, "dxgi")
#pragma comment(lib, "d3dcompiler.lib")

class GPUFence {
public:
	ID3D12Fence* fence;
	HANDLE eventHandle;
	UINT64 value = 0;

	void Create(ID3D12Device5* device) {
		device->CreateFence(value, D3D12_FENCE_FLAG_NONE, IID_PPV_ARGS(&fence));
		eventHandle = CreateEvent(NULL, FALSE, FALSE, NULL);
	}

	void Signal(ID3D12CommandQueue* queue) {
		queue->Signal(fence, ++value);
	}

	void Wait() {
		if (fence->GetCompletedValue() < value) {
			fence->SetEventOnCompletion(value, eventHandle);
			WaitForSingleObject(eventHandle, INFINITE);
		}
	}

	~GPUFence() {
		CloseHandle(eventHandle);
		fence->Release();
	}

	void Release() {
		if (eventHandle) {
			CloseHandle(eventHandle);
		}
		if (fence) {
			fence->Release();
			fence = nullptr;
		}
	}
};