
#pragma once

#include <Atom/RPI.Public/FeatureProcessor.h>

namespace oDerby
{
    class SnowFeatureProcessor final : public AZ::RPI::FeatureProcessor
    {
    public:
        AZ_RTTI(SnowFeatureProcessor, "{294DC0E5-3541-42AF-B5D2-F766C1D0CCB6}", AZ::RPI::FeatureProcessor);
        AZ_CLASS_ALLOCATOR(SnowFeatureProcessor, AZ::SystemAllocator);
        AZ_FEATURE_PROCESSOR(SnowFeatureProcessor);

        static void Reflect(AZ::ReflectContext* context);

        void Activate() override;
        void Deactivate() override;
        void Render(const RenderPacket&) override;
        void Simulate(const SimulatePacket&) override;

        void AddRenderPasses(AZ::RPI::RenderPipeline* renderPipeline) override;

    private:
        void AddSnowTrailComputePass(AZ::RPI::RenderPipeline& renderPipeline);
    };
}
