
#include <AzCore/Memory/SystemAllocator.h>
#include <AzCore/Module/Module.h>

#include "oDerbySystemComponent.h"

#include <oDerby/oDerbyTypeIds.h>

namespace oDerby
{
    class oDerbyModule
        : public AZ::Module
    {
    public:
        AZ_RTTI(oDerbyModule, oDerbyModuleTypeId, AZ::Module);
        AZ_CLASS_ALLOCATOR(oDerbyModule, AZ::SystemAllocator);

        oDerbyModule()
            : AZ::Module()
        {
            // Push results of [MyComponent]::CreateDescriptor() into m_descriptors here.
            m_descriptors.insert(m_descriptors.end(), {
                oDerbySystemComponent::CreateDescriptor(),
            });
        }

        /**
         * Add required SystemComponents to the SystemEntity.
         */
        AZ::ComponentTypeList GetRequiredSystemComponents() const override
        {
            return AZ::ComponentTypeList{
                azrtti_typeid<oDerbySystemComponent>(),
            };
        }
    };
}// namespace oDerby

#if defined(O3DE_GEM_NAME)
AZ_DECLARE_MODULE_CLASS(AZ_JOIN(Gem_, O3DE_GEM_NAME), oDerby::oDerbyModule)
#else
AZ_DECLARE_MODULE_CLASS(Gem_oDerby, oDerby::oDerbyModule)
#endif
