{
    // Points to the compute AZSL file containing TrailCompute_MainCS.
    "Source": "./SnowTrailCompute.azsl",

    // Declares the compute entry point so Atom's Asset Processor compiles a
    // compute PSO for it.
    "ProgramSettings": {
        "EntryPoints": [
            {
                "name": "TrailCompute_MainCS",
                "type": "Compute"
            }
        ]
    }
}