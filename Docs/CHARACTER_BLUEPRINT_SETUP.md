# Character & Camera Blueprint Setup (Placeholder Assets)

Because `.uasset` binary assets (Enhanced Input, Animation Blueprints, Skeletal Meshes) must be created or imported inside Unreal Editor, follow these steps after compiling the C++ project on Windows:

## 1. Enhanced Input Assets (`/Game/Input/`)
The 12 Phase 03 `InputAction` assets and `IMC_OEFDefault` (23 KBM + Gamepad mappings, with separate `IA_MoveGamepad`, `IA_LookGamepad`, and `IA_AimGamepad` plus `Mouse Wheel` freed for Phase 5 weapon switching) are generated in `Content/Input/` and wired into `Content/Characters/BP_OEFCharacter.uasset` and `Content/Characters/BP_OEFPlayerController.uasset`.

> **Manual Editor Step Remaining:** In `IMC_OEFDefault`, add a `Negate` modifier with **`X=false, Y=true, Z=false`** on `Mouse2D` (`IA_Look`) and `Gamepad_Right2D` (`IA_LookGamepad`) — UE 5.4 Python blocks editing `EditInstanceOnly` `bX`/`bY`/`bZ` on `InputModifierNegate` templates. Also assign Phase 05 combat actions (`FireAction`, `ReloadAction`, `NextWeaponAction`, `PrevWeaponAction`) in `BP_OEFCharacter` when created.

| Asset Name | Value Type | Default Binding |
| :--- | :--- | :--- |
| `IA_Move` | `Axis2D (Vector2D)` | `W/S/A/D` (Swizzle/Negate modifiers) |
| `IA_MoveGamepad` | `Axis2D (Vector2D)` | `Gamepad Left Stick` (`LeftStickDeadzone` + `MovementSensitivity`) |
| `IA_Look` | `Axis2D (Vector2D)` | `Mouse XY 2D-Axis` (no deadzone) |
| `IA_LookGamepad` | `Axis2D (Vector2D)` | `Gamepad Right Stick` (`RightStickDeadzone` + `DeltaSeconds` turn rate) |
| `IA_Jump` | `Digital (bool)` | `Space Bar` / `Gamepad A (Cross)` |
| `IA_Sprint` | `Digital (bool)` | `Left Shift` / `Gamepad LS (L3)` |
| `IA_Walk` | `Digital (bool)` | `Left Alt` / `Gamepad LB (L1)` |
| `IA_Crouch` | `Digital (bool)` | `C` / `Gamepad B (Circle)` |
| `IA_Aim` | `Digital (bool)` | `Right Mouse Button` |
| `IA_AimGamepad` | `Axis1D (float)` | `Gamepad LT (L2)` (honors `TriggerDeadzone`) |
| `IA_SwitchShoulder` | `Digital (bool)` | `V` / `Gamepad RS (R3)` |
| `IA_CameraZoom` | `Axis1D (float)` | `=` / `-` / `D-Pad Up/Down` (`Mouse Wheel` reserved for weapons) |

## 2. Placeholder Character & Animation Blueprint
1. Import or enable the **Unreal Engine 5 Third Person Content Pack** (Mannequin `SKM_Quinn` / `SKM_Manny`) into `/Game/Characters/Placeholder/` as a temporary stand-in until original WWII soldier meshes are imported.
2. Create `ABP_OEFCharacter` inheriting from **`UOEFAnimInstance`**.
   - Use `MovementState`, `GroundSpeed`, `Direction`, `bIsInAir`, `bIsCrouching`, `bIsSprinting`, `bIsWalking`, `bIsAiming`, `AimPitch`, and `AimYaw` in the AnimGraph State Machine & 2D Locomotion BlendSpace.
3. Create `BP_OEFCharacter` inheriting from **`AOEFCharacter`**.
   - Assign the placeholder Skeletal Mesh and `ABP_OEFCharacter` to `Mesh`.
   - Assign all `IA_*` Input Actions in Class Defaults → `OEF|Input`.
4. Create `BP_OEFPlayerController` inheriting from **`AOEFPlayerController`**.
   - Assign `IMC_OEFDefault` to `DefaultMappingContext`.
5. Set `BP_OEFCharacter` as `DefaultPawnClass` and `BP_OEFPlayerController` as `PlayerControllerClass` in your GameMode Blueprint.
