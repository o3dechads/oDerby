
#include <Source/Atom/SnowFeatureProcessor.h>

#include <AzCore/Serialization/SerializeContext.h>
#include <Atom/RPI.Public/Pass/PassFilter.h>
#include <Atom/RPI.Public/Pass/PassSystemInterface.h>
#include <Atom/RPI.Public/RenderPipeline.h>
#include <Atom/RPI.Reflect/Pass/PassRequest.h>
#include <O3deUtils/Core/AzCoreUtils.h>
#include <AzCore/Console/ILogger.h>

namespace oDerby
{
    void SnowFeatureProcessor::Reflect(AZ::ReflectContext* context)
    {
        if (auto* serializeContext = azrtti_cast<AZ::SerializeContext*>(context))
        {
            serializeContext->Class<SnowFeatureProcessor, AZ::RPI::FeatureProcessor>()
                ->Version(0);
        }
    }

    void SnowFeatureProcessor::Activate()
    {
    }

    void SnowFeatureProcessor::Deactivate()
    {
    }

    void SnowFeatureProcessor::Render(const RenderPacket&)
    {
    }

    void SnowFeatureProcessor::Simulate(const SimulatePacket&)
    {
    }

    void SnowFeatureProcessor::AddRenderPasses(AZ::RPI::RenderPipeline* renderPipeline)
    {
        // @Christian: TODO: [atom] This isn't getting called, despite the `SnowFeatureLevelComponent` activating.

        AZ_Assert(renderPipeline, "Shouldn't ever be null.");
        if (renderPipeline->FindFirstPass(AZ::Name("SnowTrailComputePass")))
        {
            // Already has our pass.
            return;
        }

        AddSnowTrailComputePass(*renderPipeline);
    }

    void SnowFeatureProcessor::AddSnowTrailComputePass(AZ::RPI::RenderPipeline& renderPipeline)
    {
        auto& passSystemInterface = O3deUtils::GetInterfaceAsserted<AZ::RPI::PassSystemInterface>();

        {
            AZ::RPI::PassRequest passRequest;
            passRequest.m_passName = AZ::Name("SnowTrailComputePass");
            passRequest.m_templateName = AZ::Name("SnowTrailComputePassTemplate");

            AZ::RPI::Ptr<AZ::RPI::Pass> pass = passSystemInterface.CreatePassFromRequest(&passRequest);
            if (pass)
            {
                const bool isSuccess = renderPipeline.AddPassBefore(pass, AZ::Name("Forward"));
                if (isSuccess)
                {
                    AZLOG_INFO("Inserted pass %s before Forward pass in pipeline %s.", passRequest.m_passName.GetCStr(), renderPipeline.GetId().GetCStr());
                }
                else
                {
                    AZLOG_ERROR("Failed to insert pass %s before Forward pass in pipeline %s.", passRequest.m_passName.GetCStr(), renderPipeline.GetId().GetCStr());
                }
            }
            else
            {
                AZLOG_ERROR("Failed to create pass %s.", passRequest.m_passName.GetCStr(), renderPipeline.GetId().GetCStr());
            }
        }
    }
}
