#include "Sample3DSceneRenderer.h"
#include "SampleFpsTextRenderer.h"
#include "llc_d3d_device_resources.h"

#include "llc_engine_d3d.h"
#include "llc_window.h"

#include "llc_image.h"
#include "llc_file.h"

#ifndef LLC_ENGINE_D3D_APP_H_23627
#define LLC_ENGINE_D3D_APP_H_23627

namespace llc
{
	tplt<tpnm _tColor>
	stct SD3DGUIResources {
		tydf	img<_tColor>			TRenderTarget;

		TRenderTarget					RenderTarget			= {};

		// We need to render the GUI separately to compose DirectX target from a dynamic texture.
		pcom<ID3D11BlendState>			BlendState				= {};
		pcom<ID3D11RasterizerState>		RasterizerState			= {};
		pcom<ID3D11SamplerState>		SamplerState			= {};
		pcom<ID3D11DepthStencilState>	DepthStencilState		= {};	// - Size-dependent
		//																= {}
		pcom<ID3D11Buffer>				IndexBuffer				= {};
		pcom<ID3D11Buffer>				VertexBuffer			= {};
		pcom<ID3D11Buffer>				ConstantBufferScene		= {};
		pcom<ID3D11Buffer>				ConstantBufferNode		= {};
		pcom<ID3D11InputLayout>			InputLayout				= {};
		pcom<ID3D11VertexShader>		VertexShader			= {};
		pcom<ID3D11PixelShader>			PixelShader				= {};
		pcom<ID3D11ShaderResourceView>	ShaderResourceView		= {};
		pcom<ID3D11Texture2D>			Texture2D				= {};	// - Size-dependent

		void							ReleaseDeviceResources	() {
			BlendState						= {};
			RasterizerState					= {};
			SamplerState					= {};
			DepthStencilState				= {};

			IndexBuffer						= {};
			VertexBuffer					= {};
			ConstantBufferScene				= {};
			ConstantBufferNode				= {};
			InputLayout						= {};
			VertexShader					= {};
			PixelShader						= {};
			ShaderResourceView				= {};
			Texture2D						= {};
		}

		err_t			CreateSizeDependentResources(ID3D11Device3 * d3dDevice, n2u1_t windowSize)	{
			if_fail_fe(RenderTarget.resize(windowSize.u2(), {0, 0, 0, 0}));
			if_fail_fe(d3dCreateTextureDynamic(d3dDevice, Texture2D, ShaderResourceView, RenderTarget));
			return 0;
		}

		err_t			CreateDeviceResources		(ID3D11Device3 * d3dDevice)	{
			{		
				pcom<ID3D11Buffer>	constantBuffer;
				D3D11_BUFFER_DESC			constantBufferDesc			= {sizeof(SRenderNodeConstants)};
				constantBufferDesc.BindFlags= D3D11_BIND_CONSTANT_BUFFER;
				llc_hrcall(d3dDevice->CreateBuffer(&constantBufferDesc, nullptr, &constantBuffer));
				ConstantBufferNode		= constantBuffer;
			}
			{
				pcom<ID3D11Buffer>	constantBuffer;
				D3D11_BUFFER_DESC			constantBufferDesc			= {sizeof(SEngineSceneConstants)};
				constantBufferDesc.BindFlags= D3D11_BIND_CONSTANT_BUFFER;
				llc_hrcall(d3dDevice->CreateBuffer(&constantBufferDesc, nullptr, &constantBuffer));
				ConstantBufferScene		= constantBuffer;
			}
			{
				// Load shaders asynchronously.
				pcom<ID3D11InputLayout>	inputLayout	;
				pcom<ID3D11VertexShader>	vertexShader;

				vcst_t					shaderName					= "vsGUI";
				sc_t						shaderFileName	[1024]		= {};
				cxpr	D3D11_INPUT_ELEMENT_DESC	vertexDesc []		=
					{ { "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 00, D3D11_INPUT_PER_VERTEX_DATA, 0 }
					, { "TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 0, 12, D3D11_INPUT_PER_VERTEX_DATA, 0 }
					};
				sprintf_s(shaderFileName, "%s.cso", shaderName.begin());

				as0_t				fileVS;
				if_fail_fe(fileToMemory(vcst_t{shaderFileName}, fileVS));
				// After the vertex shader file is loaded, create the shader and input layout.
				llc_hrcall(d3dDevice->CreateVertexShader(&fileVS[0], fileVS.size(), nullptr, &vertexShader));
				llc_hrcall(d3dDevice->CreateInputLayout(vertexDesc, ARRAYSIZE(vertexDesc), &fileVS[0], fileVS.size(), &inputLayout)); 
				InputLayout				= inputLayout;
				VertexShader			= vertexShader;
			}
			{
				vcst_t					shaderName							= "psGUI";
				sc_t							shaderFileName	[1024]				= {};
				pcom<ID3D11PixelShader>	pixelShader;
				sprintf_s(shaderFileName, "%s.cso", shaderName.begin());
				as0_t					filePS;
				if_fail_fe(fileToMemory(vcst_t{shaderFileName}, filePS));

				llc_hrcall(d3dDevice->CreatePixelShader(&filePS[0], filePS.size(), nullptr, &pixelShader));
				PixelShader					= pixelShader;
			}
			{
#pragma pack(push, 1)
				stct SPosUV  {
					n3f2_t		Position;
					n2f2_t		UV;
				};
#pragma pack(pop)
				constexpr SPosUV			vertices[4]				= {{{-1, 1}, {0, 0}},{{1, 1}, {1, 0}},{{-1, -1}, {0, 1}}, {{1, -1}, {1, 1}}};

				D3D11_SUBRESOURCE_DATA		vertexBufferData		= {vertices};
				D3D11_BUFFER_DESC			vertexBufferDesc		= {sizeof(SPosUV) * 4};
				vertexBufferDesc.BindFlags	= D3D11_BIND_VERTEX_BUFFER;
				pcom<ID3D11Buffer>	d3dBuffer;
				llc_hrcall(d3dDevice->CreateBuffer(&vertexBufferDesc, &vertexBufferData, &d3dBuffer));
				VertexBuffer				= d3dBuffer;
			}
			{
				constexpr u1_t			indices[]							= {0, 1, 2, 1, 3, 2};
				D3D11_SUBRESOURCE_DATA		vertexBufferData					= {indices};
				D3D11_BUFFER_DESC			vertexBufferDesc					= {sizeof(u1_t) * 6};
				vertexBufferDesc.BindFlags	= D3D11_BIND_INDEX_BUFFER;
				pcom<ID3D11Buffer>	d3dBuffer;
				llc_hrcall(d3dDevice->CreateBuffer(&vertexBufferDesc, &vertexBufferData, &d3dBuffer));
				IndexBuffer				= d3dBuffer;
			}
			// 3515504948
			{
				// Create a sampler state
				D3D11_SAMPLER_DESC			samDesc					= {};
				samDesc.Filter			= D3D11_FILTER_MIN_MAG_MIP_POINT;
				samDesc.AddressU		= D3D11_TEXTURE_ADDRESS_CLAMP;
				samDesc.AddressV		= D3D11_TEXTURE_ADDRESS_CLAMP;
				samDesc.AddressW		= D3D11_TEXTURE_ADDRESS_CLAMP;
				samDesc.MaxAnisotropy	= 1;
				samDesc.ComparisonFunc	= D3D11_COMPARISON_ALWAYS;
				samDesc.MaxLOD			= D3D11_FLOAT32_MAX;

				pcom<ID3D11SamplerState>	samplerState;
				llc_hrcall(d3dDevice->CreateSamplerState(&samDesc, &samplerState));
				SamplerState			= samplerState;
			}
			{ // straight
				D3D11_BLEND_DESC			blendDesc				= {};
				blendDesc.RenderTarget[0].BlendEnable			= TRUE;
				blendDesc.RenderTarget[0].SrcBlend				=
				blendDesc.RenderTarget[0].SrcBlendAlpha			= D3D11_BLEND_SRC_ALPHA;
				blendDesc.RenderTarget[0].DestBlend				=
				blendDesc.RenderTarget[0].DestBlendAlpha		= D3D11_BLEND_INV_SRC_ALPHA;
				blendDesc.RenderTarget[0].BlendOp				=
				blendDesc.RenderTarget[0].BlendOpAlpha			= D3D11_BLEND_OP_ADD;
				blendDesc.RenderTarget[0].RenderTargetWriteMask	= D3D11_COLOR_WRITE_ENABLE_ALL;
				pcom<ID3D11BlendState>	blendState;
				llc_hrcall(d3dDevice->CreateBlendState(&blendDesc, &blendState));
				BlendState					= blendState;
			}
			{
				D3D11_RASTERIZER_DESC		rsDesc					= {};
				rsDesc.FillMode			= D3D11_FILL_SOLID;
				rsDesc.CullMode			= D3D11_CULL_BACK;
				rsDesc.DepthClipEnable	= false;
				pcom<ID3D11RasterizerState>	rasterizerState;
				llc_hrcall(d3dDevice->CreateRasterizerState(&rsDesc, &rasterizerState));
				RasterizerState			= rasterizerState;
			}
			//{
			//	D3D11_RASTERIZER_DESC		rsDesc					= {};
			//	rsDesc.FillMode			= D3D11_FILL_WIREFRAME;
			//	rsDesc.CullMode			= D3D11_CULL_BACK;
			//	rsDesc.DepthClipEnable	= false;
			//	pcom<ID3D11RasterizerState>	rasterizerState;
			//	llc_hrcall(d3dDevice->CreateRasterizerState(&rsDesc, &rasterizerState));
			//	RasterizerState			= rasterizerState;
			//}
			{ // disabled
				D3D11_DEPTH_STENCIL_DESC	depthStencilDesc				= {};
				depthStencilDesc.DepthEnable		= FALSE;
				depthStencilDesc.DepthWriteMask		= D3D11_DEPTH_WRITE_MASK_ALL;
				depthStencilDesc.DepthFunc			= D3D11_COMPARISON_LESS;
				depthStencilDesc.StencilEnable		= 0;
				depthStencilDesc.StencilReadMask	= D3D11_DEFAULT_STENCIL_READ_MASK;
				depthStencilDesc.StencilWriteMask	= D3D11_DEFAULT_STENCIL_WRITE_MASK;

				depthStencilDesc.FrontFace.StencilFunc			= D3D11_COMPARISON_ALWAYS;
				depthStencilDesc.FrontFace.StencilDepthFailOp	= D3D11_STENCIL_OP_KEEP;
				depthStencilDesc.FrontFace.StencilPassOp		= D3D11_STENCIL_OP_KEEP;
				depthStencilDesc.FrontFace.StencilFailOp		= D3D11_STENCIL_OP_KEEP;
				depthStencilDesc.BackFace.StencilFunc			= D3D11_COMPARISON_ALWAYS;
				depthStencilDesc.BackFace.StencilDepthFailOp	= D3D11_STENCIL_OP_KEEP;
				depthStencilDesc.BackFace.StencilPassOp			= D3D11_STENCIL_OP_KEEP;
				depthStencilDesc.BackFace.StencilFailOp			= D3D11_STENCIL_OP_KEEP;
				pcom<ID3D11DepthStencilState>	depthStencilState;
				llc_hrcall(d3dDevice->CreateDepthStencilState(&depthStencilDesc, &depthStencilState));
				DepthStencilState				= depthStencilState;
			}
			return 0;
		}

	};

	err_t			d3dGUIDraw				(::DX::D3DDeviceResources & d3dResources, SD3DGUIResources<bgra> & guiStuff);

	stct SD3DApplication : DX::IDeviceNotify {
		pobj<SEngineGraphics>		EngineGraphics;

		pobj<::DX::D3DDeviceResources>	DeviceResources			;
		Sample3DSceneRenderer			Scene					;
		SampleFpsTextRenderer			Text					;
		SD3DGUIResources<bgra>	GUIStuff				;
	
		virtual void			OnDeviceLost			() { return ReleaseDeviceResources(); }
		virtual err_t	OnDeviceRestored		() { return CreateDeviceResources(*EngineGraphics); }

		err_t			Shutdown				()	{
			DeviceResources->m_swapChain->SetFullscreenState(FALSE, 0);
			ReleaseDeviceResources();
			Scene			= {};
			Text			= {};
			GUIStuff		= {};
			DeviceResources	= {};
			return 0;
		}
		err_t			Initialize				(HWND hWnd, cnst pobj<SEngineGraphics> & engineGraphics)	{
			EngineGraphics			= engineGraphics;

			if_fail_fe(DeviceResources->Initialize());
			if_fail_fe(DeviceResources->SetWindow(hWnd));
			DeviceResources->RegisterDeviceNotify(this);
			if_fail_fe(Scene.Initialize(DeviceResources));
			if_fail_fe(Text .Initialize(DeviceResources));
			return 0;
		}
		err_t			Initialize				(SWindow & window, cnst pobj<SEngineGraphics> & engineGraphics)	{ return Initialize(window.PlatformDetail.WindowHandle, engineGraphics); }

		// Notifies renderers that device resources need to be released.
		void					ReleaseDeviceResources	()	{
			Scene		.ReleaseDeviceResources();
			Text		.ReleaseDeviceResources();
			GUIStuff	.ReleaseDeviceResources();
		}
		// Notifies renderers that device resources may now be recreated.

		err_t			CreateDeviceDependentEngineResources(ID3D11Device3 * d3dDevice,  cnst SEngineGraphics & engineGraphics)	{
			if_fail_fe(d3dCreateBuffersFromEngineMeshes		(d3dDevice, engineGraphics.Meshes	, engineGraphics.Buffers, Scene.IndexBuffer, Scene.VertexBuffer));
			if_fail_fe(d3dCreateTexturesFromEngineSurfaces		(d3dDevice, engineGraphics.Surfaces	, Scene.ShaderResourceView));
			if_fail_fe(d3dCreatePixelShadersFromEngineShaders	(d3dDevice, engineGraphics.Shaders	, Scene.PixelShader));
			return 0;
		}
		err_t			CreateDeviceResources	(cnst SEngineGraphics & engineGraphics)	{
			ID3D11Device3				* pd3dDevice			= DeviceResources->GetD3DDevice();
			if_fail_fe(Scene		.CreateDeviceResources(pd3dDevice));
			if_fail_fe(Text		.CreateDeviceResources(DeviceResources->GetD2DDeviceContext()));
			if_fail_fe(GUIStuff	.CreateDeviceResources(pd3dDevice));
			if_fail_fe(CreateDeviceDependentEngineResources(pd3dDevice, engineGraphics));
			return 0; 
		}

		err_t			CreateSizeDependentResources(n2u1_t windowSize)	{
			if_fail_fe(Scene		.CreateSizeDependentResources(DeviceResources->GetOutputSize(), DeviceResources->GetOrientationTransform3D()));
			if_fail_fe(GUIStuff	.CreateSizeDependentResources(DeviceResources->GetD3DDevice(), windowSize));
			return 0;
		}

		err_t			SetWindowSize			(n2u1_t windowSize)	{
			if_fail_fe(DeviceResources->SetLogicalSize(windowSize.f2()));
			if_fail_fe(CreateSizeDependentResources(windowSize));
			return 0;
		}
	};

	err_t			d3dDrawEngineScene		(Sample3DSceneRenderer & d3dScene, cnst SEngineScene & engineScene, cnst n2u1_t & targetMetrics, cnst n3f2_t & lightPos, cnst n3f2_t & cameraPosition, cnst n3f2_t & cameraTarget, cnst minmaxf2_t & nearFar, f3_t time = 0);
	err_t			d3dAppDraw				(SD3DApplication & d3dApp, cnst SEngineScene & engineScene, cnst rgbaf & clearColor, cnst n3f2_t & lightPos, cnst n3f2_t & cameraPosition, cnst n3f2_t & cameraTarget, cnst minmaxf2_t & nearFar, f3_t time = 0);
};

#endif // LLC_ENGINE_D3D_APP_H_28903749823
