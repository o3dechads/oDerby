
#include <AzCore/Module/Module.h>
#include <AzCore/Memory/SystemAllocator.h>
#include <oDerbyTypeIds.h>
#include <Source/oDerbySystemComponent.h>
#include <Source/AutoGen/AutoComponentTypes.h>
#include <Source/Components/MyExperimentComponent.h>
#include <Source/Components/MoverComponent.h>
#include <Source/Components/MoverClientInputInjectorComponent.h>
// @Christian: TODO: [todo] Make our own `CreateComponentDescriptors` function for our own custom AutoGen components, similar to the Multiplayer gem's AutoComponents.
#include <Source/AutoGen/MainMenuGameStateLevelComponent.GameStateLevelComponent.h>
#include <Source/Components/TriggerDetectComponent.h>
#include <Source/Components/AudioCommandComponent.h>

namespace oDerby
{
    class oDerbyModule : public AZ::Module
    {
    public:
        AZ_RTTI(oDerbyModule, oDerbyModuleTypeId, AZ::Module);
        AZ_CLASS_ALLOCATOR(oDerbyModule, AZ::SystemAllocator);

        oDerbyModule()
        {
            m_descriptors.insert(m_descriptors.end(), {
                oDerbySystemComponent::CreateDescriptor(),
                MyExperimentComponent::CreateDescriptor(),
                MoverComponent::CreateDescriptor(),
                MoverClientInputInjectorComponent::CreateDescriptor(),
                MainMenuGameStateLevelComponent::CreateDescriptor(),
                TriggerDetectComponent::CreateDescriptor(),
                AudioCommandComponent::CreateDescriptor(),
                }
            );

            // Create descriptors for our auto-components. Important: These are supposed to be the last descriptors added.
            CreateComponentDescriptors(m_descriptors);
        }

        AZ::ComponentTypeList GetRequiredSystemComponents() const override
        {
            return AZ::ComponentTypeList{
                azrtti_typeid<oDerbySystemComponent>(),
            };
        }
    };
}

#if defined(AZ_MONOLITHIC_BUILD)
    #if defined(O3DE_GEM_NAME)
    AZ_DECLARE_MODULE_CLASS(AZ_JOIN(Gem_, O3DE_GEM_NAME, _Client), oDerby::oDerbyModule)
    #else
    AZ_DECLARE_MODULE_CLASS(Gem_${SanitizedCppName}_Client, oDerby::oDerbyModule);
    #endif

    #if defined(O3DE_GEM_NAME)
    AZ_DECLARE_MODULE_CLASS(AZ_JOIN(Gem_, O3DE_GEM_NAME,_Server), oDerby::oDerbyModule)
    #else
    AZ_DECLARE_MODULE_CLASS(Gem_${SanitizedCppName}_Server, oDerby::oDerbyModule);
    #endif
#endif

#if defined(O3DE_GEM_NAME)
AZ_DECLARE_MODULE_CLASS(AZ_JOIN(Gem_, O3DE_GEM_NAME), oDerby::oDerbyModule)
#else
AZ_DECLARE_MODULE_CLASS(Gem_oDerby, oDerby::oDerbyModule)
#endif
