
# It's our job to define this cmake variable which the `ly_include_cmake_file_list` function looks at after this file is done being processed.
set(FILES)

list(APPEND FILES
    Source/oDerbySystemComponent.cpp
    Source/oDerbySystemComponent.h
    Source/SettingsRegistryAccessors.cpp
    Source/Components/PlaceholderMultiplayerComponent.h
    Source/Components/PlaceholderMultiplayerComponent.cpp
    Source/Components/PlaceholderMultiplayerComponentController.h
    Source/Components/PlaceholderMultiplayerComponentController.cpp
    Source/Components/MyExperimentComponent.h
    Source/Components/MyExperimentComponent.cpp
    Source/Components/MoverComponent.h
    Source/Components/MoverComponent.cpp
    Source/Components/MoverClientInputInjectorComponent.h
    Source/Components/MoverClientInputInjectorComponent.cpp
    Source/GameStates/MainMenu.h
    Source/GameStates/MainMenu.cpp
    Source/Components/TriggerDetectComponent.h
    Source/Components/TriggerDetectComponent.cpp
    Source/Components/SnowFeatureLevelComponent.h
    Source/Components/SnowFeatureLevelComponent.cpp
    Source/Atom/SnowFeatureProcessor.h
    Source/Atom/SnowFeatureProcessor.cpp
)
