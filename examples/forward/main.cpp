
#include "Axiom.hpp"
#include "volk.h"

AXM_OVERRIDE_GLOBAL_NEW()

using namespace axm;

static aml::Mat44 g_MVP;
static Transform  g_Transform;
static Camera     g_Cam;
namespace
{
struct Drawable
{
	AssetHandle    m_TextureAsset;
	Texture*       m_Texture = nullptr;
	const GPUMesh* m_Mesh    = nullptr;
	vku::Material  m_Material;
};
}  // namespace

int main()
{
	const Timer initTimer = {};

	AxiomEngine init      = AxiomEngine::Init();
	AXM_ASSERT(init.m_OK, "Failed to start AXIOM");

	vku::VkState& vk                 = init.GetGPU().VK();

	g_Transform.m_Scale              = aml::Vec3(0.2f, 0.2f, 0.2f);
	g_MVP                            = GetMVP(g_Transform, g_Cam);

	vku::VertexDescription  vertDesc = vertex::PosNormalUV::GetVertexDescription(vk);

	Shader                  cube(vk, "resources/shaders/cube.vert", "resources/shaders/cube.frag");

	vku::RasterizationState rasterState = vku::defaults::DefaultRasterState;
	vku::VkPipelineData     pipeline    = pipeline::CreateRasterPipeline(vk,
	                                                                     cube,
	                                                                     vertDesc,
	                                                                     rasterState,
	                                                                     vk.m_SwapchainImageRenderPass,
	                                                                     vk.m_SwapChainImageExtent,
	                                                                     1);

	const f64               msInitTime  = initTimer.ElapsedMillisecondsF();
	AXM_LOG_INFO("Init took {} ms", msInitTime);
	AXM_LOG_INFO("Starting Axiom Main Loop");

	auto drawables = DynArray<Drawable>{};

	auto on_loaded = [&](Asset* asset)
	{
		const auto* model = dynamic_cast<ModelAsset*>(asset);
		if (model == nullptr)
		{
			return;
		}
		for (const auto& entry : model->m_Data.m_Meshes)
		{
			Drawable drawable;
			drawable.m_Mesh = &entry.m_Mesh;
			if (entry.m_MaterialIndex < model->m_Data.m_Materials.size())
			{
				drawable.m_TextureAsset =
				        model->m_Data.m_Materials[entry.m_MaterialIndex].m_TextureMaps[TextureMapType::Albedo].m_Handle;
			}
			drawable.m_Material = vku::Material::Create(vk, cube.m_Program);
			drawable.m_Material.CreateBuffer(vk, 0, 0);
			drawables.push_back(std::move(drawable));
		}
	};

	init.GetAssetManager().LoadAsset("/models/sponza/Sponza.gltf", AssetType::Model, on_loaded);
	init.GetAssetManager().LoadAsset("/models/dancing/source/silly_dancing.fbx", AssetType::Model);

	FlyCamController controller(init.GetInput(), init.GetWindow());

	while (init.Running())
	{
		if (init.PreFrame())
		{
			auto viewport              = viewports::GetFullscreenViewport(init.GetWindow().m_Window);
			g_Cam.m_ViewportDimensions = viewport.m_Dimensions;
			controller.Update(g_Cam, CAST(init.m_DeltaTime, f32));
			g_MVP = GetMVP(g_Transform, g_Cam);

			for (auto& drawable : drawables)
			{
				if (drawable.m_Texture == nullptr && drawable.m_TextureAsset != AssetHandle::BAD)
				{
					if (const auto asset = init.GetAssetManager().GetAsset(drawable.m_TextureAsset))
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
					        meshes::DrawMesh(viewport, *drawable.m_Mesh, cmd);
				        }

				        init.GetGPU().NanoVG().EndFrame();

				        vkCmdEndRenderPass(cmd);
			        });
		}

		profiler::ProfilerImGuiWindow(init);

		if (ImGui::Begin("Example (Forward)"))
		{
			ImGuiEx::TransformEdit(g_Transform);
			ImGuiEx::CameraEdit(g_Cam);
			ImGuiEx::FlyCamControllerEdit(controller);
		}
		ImGui::End();

		init.PostFrame();
	}
}
