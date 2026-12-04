
#include "Axiom.hpp"
#include "SpaceInvaders.hpp"

static constexpr bool ENABLE_MEMORY_LOGGING = false;
static constexpr bool ENABLE_ASSERTIONS = false;

AXM_OVERRIDE_GLOBAL_NEW(ENABLE_MEMORY_LOGGING, ENABLE_ASSERTIONS)

using namespace axm;

static aml::Mat44 g_MVP;
static Transform  g_Transform;
static Camera     g_Cam;

static aml::Mat44 GetMVP(const Transform& trans, const Camera& cam)
{
	return cam.GetViewProjectionMatrix() * trans.GetModelMatrix();
}

int main()
{
	const Timer initTimer = {};

	AxiomEngine init      = AxiomEngine::Init();
	AXM_ASSERT(init.m_OK, "Failed to start AXIOM");

	vku::VkState& vk                 = init.m_Renderer.m_GPU->m_VK;

	g_Transform.m_Scale              = aml::Vec3(0.2f, 0.2f, 0.2f);
	g_MVP                            = GetMVP(g_Transform, g_Cam);

	SpaceInvaders::SpaceInvadersFSM fsm = SpaceInvaders::GetFSM();


	vku::VertexDescription  vertDesc = vertex::PosNormalUV::GetVertexDescription(vk);

	Shader                  cube(vk, "resources/shaders/cube.vert", "resources/shaders/cube.frag");

	vku::RasterizationState rasterState = vku::defaults::DefaultRasterState;
	vku::VkPipelineData     pipeline    = pipeline::CreateRasterPipeline(
            vk, cube, vertDesc, rasterState, vk.m_SwapchainImageRenderPass, vk.m_SwapChainImageExtent, 1);

	const f64 msInitTime = initTimer.ElapsedMillisecondsF();
	AXM_LOG("Init took {} ms", msInitTime);
	AXM_LOG("Starting Axiom Main Loop");

	auto drawables = DynArray<SpaceInvaders::Drawable>{};

	auto on_loaded = [&](Asset* asset)
	{
		auto try_load_model = [&]() -> bool
		{
			const auto* model = dynamic_cast<ModelAsset*>(asset);

			if (model)
			{
				AXM_LOG("Asset contains {} meshes", model->m_Data.m_Meshes.size());
				AXM_LOG("Asset contains {} materials", model->m_Data.m_Materials.size());
				AXM_LOG("Asset contains {} skeletal meshes", model->m_Data.m_SkeletalMeshes.size());

				for (const auto& entry : model->m_Data.m_Meshes)
				{
					SpaceInvaders::Drawable drawable;
					drawable.m_Mesh = entry.m_Mesh;
					if (entry.m_MaterialIndex < model->m_Data.m_Materials.size() && model->m_Data.m_Materials[entry.m_MaterialIndex].m_TextureMaps.size() > TextureMapType::Diffuse)
					{
						drawable.m_TextureAsset = model->m_Data.m_Materials[entry.m_MaterialIndex]
														  .m_TextureMaps[TextureMapType::Diffuse]
														  .m_Handle;
					}

					drawable.m_Material = vku::Material::Create(vk, cube.m_Program);
					drawable.m_Material.CreateBuffer(vk, 0, 0);
					drawables.push_back(std::move(drawable));
				}
			}

			return true;
		};

		AXM_LOG("Handling asset load. Path: {}, Type: {}", asset->m_Path.string(), CAST(asset->m_Handle.m_AssetType, i64));

		bool success = false;

		if (asset->m_Handle.m_AssetType == AssetType::Model)
		{
			if (try_load_model())
			{
				success = true;
			}
		}
		else
		{
			AXM_LOG_ERROR("Unhandled asset load type: {}", CAST(asset->m_Handle.m_AssetType, i64));
		}

		if (success)
		{
			AXM_LOG("Asset load handling successful: {}", asset->m_Path.string());
		}
		else
		{
			AXM_LOG_ERROR("Asset load handling failed: {}", asset->m_Path.string());
		}
	};

	//init.m_AssetManager.LoadAsset("/models/sponza/Sponza.gltf", AssetType::Model,on_loaded);
	//init.m_AssetManager.LoadAsset("/models/dancing/source/silly_dancing.fbx", AssetType::Model);
	init.m_AssetManager.LoadAsset("/models/test_scene/TestScene.glb", AssetType::Model, on_loaded);

	FlyCamController controller(init.m_Input, init.m_Window);

	while (init.m_Running)
	{
		if (init.PreFrame())
		{
			auto viewport              = viewports::GetFullscreenViewport(init.m_Window.m_Window);
			g_Cam.m_ViewportDimensions = viewport.m_Size;
			controller.Update(g_Cam, CAST(init.m_DeltaTime, f32));
			g_MVP = GetMVP(g_Transform, g_Cam);

			for (auto& drawable : drawables)
			{
				if (drawable.m_Texture == nullptr && drawable.m_TextureAsset != AssetHandle::BAD)
				{
					if (const auto asset = init.m_AssetManager.GetAsset(drawable.m_TextureAsset))
					{
						drawable.m_Texture = &dynamic_cast<TextureAsset*>(asset)->m_Data;
					}
				}

				drawable.m_Material.SetBuffer(vk.m_CurrentFrameIndex, 0, 0, g_MVP);
				if (drawable.m_Texture)
				{
					drawable.m_Material.SetSampler(vk, "diffuse", drawable.m_Texture->m_Texture);
				}
			}

			vku::commands::RecordGraphicsCommands(
			        vk,
			        [&](VkCommandBuffer& cmd, uint32_t frame)
			        {
				        vku::render_passes::BeginSwapchainRenderPass(vk, cmd);

				        vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, pipeline.m_Pipeline);

				        for (auto& drawable : drawables)
				        {
					        vkCmdBindDescriptorSets(cmd,
					                                VK_PIPELINE_BIND_POINT_GRAPHICS,
					                                pipeline.m_PipelineLayout,
					                                0,
					                                1,
					                                &drawable.m_Material.m_DescriptorSets[0].m_Sets[frame],
					                                0,
					                                nullptr);
					        meshes::DrawMesh(viewport, drawable.m_Mesh, cmd);
				        }

				        auto      nvg     = init.m_Renderer.m_GPU->m_VK.m_NanoVG;
				        const f32 width   = CAST(init.m_Window.m_Width, f32);
				        const f32 height  = CAST(init.m_Window.m_Height, f32);

				        NVGpaint  bgPaint = nvgRadialGradient(nvg,
                                                             width * 0.5f,
                                                             height * 0.5f,
                                                             width * 0.2f,
                                                             width * 0.7f,
                                                             nvgRGBA(25, 30, 44, 255),
                                                             nvgRGBA(10, 12, 18, 255));
				        nvgEndFrame(nvg);

				        vkCmdEndRenderPass(cmd);
			        });
		}

		profiler::ProfilerImGuiWindow(init);

		static char debug_text[512] = {0};
		if (ImGui::Begin("Example (Forward)"))
		{
			ImGuiEx::TransformEdit(g_Transform);
			ImGuiEx::CameraEdit(g_Cam);
			ImGuiEx::FlyCamControllerEdit(controller);
			ImGui::InputText("Some Textbox", &debug_text[0], 512);
		}
		ImGui::End();

		if (ImGui::Begin("FSM Test"))
		{
			if (ImGui::Button("Start"))
			{
				fsm.ExternalTrigger(SpaceInvaders::Trigger::Start);
			}
			ImGui::SameLine();
			if (ImGui::Button("Die"))
			{
				fsm.ExternalTrigger(SpaceInvaders::Trigger::Die);
			}
			ImGui::Separator();
			fsm.Update();
		}
		ImGui::End();

		init.PostFrame();
	}
	for (auto& drawable : drawables)
	{
		drawable.m_Material.Free(init.m_Renderer.m_GPU->m_VK);
	}
	drawables.clear();
	pipeline.Free(init.m_Renderer.m_GPU->m_VK);
	cube.Free(init.m_Renderer.m_GPU->m_VK);
}
