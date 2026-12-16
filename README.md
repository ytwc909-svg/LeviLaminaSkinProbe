# Local skin update probe (LeviLamina)

This is a tiny client mod for the first proof: observe when Bedrock updates skin data. It does not draw anything, access network services, alter a skin, or modify the game install.

## What the evidence supports

LeviLamina's client headers expose `ClientSkinSystem::_updateClientSkin(...)` with the current `ClientSkin` and decoded skin image. The hook in `src/skin_update_hook.cpp` calls the original method unchanged, then logs whether the skin and cape image pointers exist and whether the request is asynchronous. The API signature is from LeviLamina's generated client header.

Your Bedrock version was 1.26.65.1. The administrator's guidance says to use the supported 1.26.60 line rather than expect a weekly minor release match. This scaffold therefore targets a LeviLamina **client** build; it is not claimed compatible with 1.26.65.1.

## Build

Install the Windows prerequisites listed in the official LeviLamina first-mod tutorial (Git, Visual Studio C++ workload/Windows SDK, LLVM clang-cl, xmake). From this directory, run:

```powershell
xmake f -y -p windows -a x64 -m release --target_type=client
xmake
```

The current machine did not have `xmake` or `clang-cl` on PATH when this scaffold was made, so I could not compile it here. Do not copy a DLL into Minecraft until it builds against the exact 1.26.60 client headers.

## Build on GitHub instead

The project is hosted in a private repository at [ytwc909-svg/LeviLaminaSkinProbe](https://github.com/ytwc909-svg/LeviLaminaSkinProbe). Its `.github/workflows/build.yml` runs a Windows client build and saves the output as the `skin-probe-client-windows-x64` artifact. Check the **Actions** tab for the first run and download that artifact only if the build succeeds.

The workflow uses the current LeviLamina/xmake package resolution, so a successful cloud build still needs to be checked against the exact LeviLamina/game branch you intend to use.

## Next proof

Change the skin once and check the mod log for `Skin update observed`. This first proof only confirms that skin images reach a client hook; it does not establish that custom cape geometry can be rendered or attached to the game's cape pose.

## References

- [LeviLamina mod template](https://github.com/LiteLDev/levilamina-mod-template)
- [LeviLamina hook guide](https://levimc.org/LeviLamina/developer_guides/how_to_guides/hook_guide/)
- [ClientSkinInfoData header](https://levimc.org/LeviLamina/api/d8/d80/src-client_2mc_2client_2persona_2ClientSkinInfoData_8h_source.html)
- [ClientSkinSystem API](https://docs.levimc.org/LeviLamina/api/d0/d35/classClientSkinSystem.html)
