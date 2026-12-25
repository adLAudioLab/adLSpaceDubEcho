# Build / Compilation — V0.2.3

CMake 3.22+, C++17, JUCE 9.0.7 and clap-juce-extensions at `54b3c3268ab6721a7afeef813c9e1ce43a3d0fcd` (recursive submodules).

## Dependencies / Dépendances

```sh
git clone --branch 9.0.7 --depth 1 https://github.com/juce-framework/JUCE.git
git clone https://github.com/free-audio/clap-juce-extensions.git
git -C clap-juce-extensions checkout 54b3c3268ab6721a7afeef813c9e1ce43a3d0fcd
git -C clap-juce-extensions submodule update --init --recursive
```

## Windows x64 — Visual Studio 2026

From the plugin source directory, adapt dependency paths to your installation. Depuis le dossier source du plugin, adapter les chemins des dépendances.

```powershell
cmake -S . -B Build -G "Visual Studio 18 2026" -A x64 -DJUCE_PATH="C:/AudioDev/Frameworks/JUCE" -DCLAP_JUCE_EXTENSIONS_PATH="C:/AudioDev/Frameworks/clap-juce-extensions" -DADL_BUILD_CLAP=ON -DADL_BUILD_LV2=ON
cmake --build Build --config Release --parallel 8 --target adLSpaceDubEcho_VST3 adLSpaceDubEcho_CLAP adLSpaceDubEcho_LV2 adLSpaceDubEcho_Standalone
```

## Linux x86_64 — Ubuntu 24.04

See / Voir [Linux workflow](../.github/workflows/build-linux.yml) for system dependencies.

```sh
cmake -S . -B Build -G Ninja -DCMAKE_BUILD_TYPE=Release -DJUCE_PATH="/path/to/JUCE" -DCLAP_JUCE_EXTENSIONS_PATH="/path/to/clap-juce-extensions" -DADL_BUILD_CLAP=ON -DADL_BUILD_LV2=ON
cmake --build Build --parallel 2 --target adLSpaceDubEcho_VST3 adLSpaceDubEcho_CLAP adLSpaceDubEcho_LV2 adLSpaceDubEcho_Standalone
```

Output / Sorties : `Build/adLSpaceDubEcho_artefacts/Release/`.

Use a clean Build directory when changing dependency paths or versions. Recréer le dossier Build lors d'un changement de chemin ou de version des dépendances.

V0.2.3: Windows x64 builds completed for VST3, CLAP, LV2 and Standalone. Linux build and runtime validation pending. Windows V0.2.3 runtime validation pending.
