
# It's our job to define this cmake variable which the `ly_include_cmake_file_list` function looks at after this file is done being processed.
set(FILES)

list(APPEND FILES
    Include/oDerbyConfiguration.h
    Include/oDerbyBus.h
    Include/oDerbyTypeIds.h
    Include/oDerby/SettingsRegistryAccessors.h
    Include/oDerby/LevelNames.h
    Include/oDerby/MyExperimentInterface.h
    Include/oDerby/MoverInterface.h
    Include/oDerby/MoverNetworkInputInterface.h
    Include/oDerby/TriggerDetectInterface.h
    Include/oDerby/AudioCommandInterface.h
)
