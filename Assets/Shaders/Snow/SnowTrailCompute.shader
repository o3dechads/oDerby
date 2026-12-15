{
    // Points to the compute AZSL file
    "Source": "./SnowTrailCompute.azsl",

    // Declares the compute entry point so Atom's Asset Processor compiles a compute PSO
    "ProgramSettings": {
        "EntryPoints": [
            {
                "name": "TrailCompute_MainCS",
                "type": "Compute"
            }
        ]
    }
}