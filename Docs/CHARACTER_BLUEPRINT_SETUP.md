# Character & Camera Blueprint Setup (Placeholder Assets)

Because `.uasset` binary assets (Enhanced Input, Animation Blueprints, Skeletal Meshes) must be created or imported inside Unreal Editor, follow these steps after compiling the C++ project on Windows:

## 1. Enhanced Input Assets (`/Game/Input/`)
Create an `InputMappingContext` (`IMC_OEFDefault`) and the following `InputAction` assets:

| Asset Name | Value Type | Default Binding |
| :--- | :--- | :--- |
| `IA_Move` | `Axis2D (Vector2D)` | `W/S/A/D` (Swizzle/Negate modifiers) |
| `IA_Look` | `Axis2D (Vector2D)` | `Mouse XY 2D-Axis` |
| `IA_Jump` | `Digital (bool)` | `Space Bar` |
| `IA_Sprint` | `Digital (bool)` | `Left Shift` |
| `IA_Walk` | `Digital (bool)` | `Left Alt` |
| `IA_Crouch` | `Digital (bool)` | `C` |
| `IA_Aim` | `Digital (bool)` | `Right Mouse Button` |
| `IA_SwitchShoulder` | `Digital (bool)` | `V` |
| `IA_CameraZoom` | `Axis1D (float)` | `Mouse Wheel Axis` |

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
