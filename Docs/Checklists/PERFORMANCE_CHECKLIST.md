# Performance Checklist

- [x] `PrimaryActorTick.bCanEverTick = false` by default on characters, weapons, zones, and components
- [x] `UOEFThirdPersonCameraComponent` disables tick automatically when interpolation settles
- [x] `COND_SkipOwner` used on replicated character movement/aim booleans
- [x] `Config/DefaultScalability.ini` defines Low, Medium, High, and Epic presets
- [ ] `stat unit` & Unreal Insights profiling run with 16 players on all 4 maps
- [ ] 60+ FPS verified on target Windows, Linux, and macOS specs
- [ ] Steam Deck `1280×800` Low/Medium preset benchmarked
- [ ] Network bandwidth verified <100 KB/s per client in 16-player combat
