{
    // Path to the AZSL source file containing Snow_MainVS and Snow_MainPS.
    "Source": "./Snow.azsl",

    // Atom uses Reverse-Z depth buffering (1.0 = near plane, 0.0 = far plane),
    // so GreaterEqual is standard.
    "DepthStencilState": {
        "Depth": {
            "Enable": true,
            "Write": true,
            "CompareFunc": "GreaterEqual"
        }
    },

    // Maps shader stages to their entry-point function names in Snow.azsl.
    "ProgramSettings": {
        "EntryPoints": [
            {
                "name": "Snow_MainVS",
                "type": "Vertex"
            },
            {
                "name": "Snow_MainPS",
                "type": "Fragment"
            }
        ]
    },

    // Submits meshes using this shader to Atom's main opaque forward draw list.
    "DrawList": "forward"
}