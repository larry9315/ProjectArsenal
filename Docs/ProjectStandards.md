# Project Arsenal Standards

## 1. Purpose

This document defines the working conventions for Project Arsenal. Its goals are
to keep the Unreal project consistent, make responsibilities easy to locate, and
support a production-style UI architecture that remains understandable while
the project is used as a learning experience.

When a new convention is needed, update this document in the same change that
introduces it.

## 2. Guiding Principles

1. Gameplay systems own authoritative state; widgets present that state.
2. C++ provides stable systems and reusable foundations.
3. Blueprints provide presentation, composition, animation, and rapid iteration.
4. UI updates are event-driven unless profiling justifies another approach.
5. Mouse, keyboard, and gamepad are supported from the start.
6. Accessibility, localization, loading, empty, and error states are normal
   requirements rather than final-pass additions.
7. Build a small complete workflow before expanding content.

## 3. Repository Structure

```text
ProjectArsenal/
|-- Config/                 Project and engine configuration
|-- Content/ProjectArsenal/ Project-owned Unreal assets
|-- Docs/                   Architecture, standards, and learning notes
|-- Source/ProjectArsenal/  Runtime C++ module
`-- ProjectArsenal.uproject
```

Generated directories such as `Binaries`, `DerivedDataCache`, `Intermediate`,
and `Saved` must not be committed.

All project-owned Unreal assets must live under `/Game/ProjectArsenal`. Imported
asset packs may retain their own top-level folder when moving them would break
references or make future updates difficult.

## 4. Content Folder Ownership

```text
/Game/ProjectArsenal
|-- Art
|   |-- Materials
|   |-- Meshes
|   `-- Textures
|-- Audio
|   |-- Music
|   `-- UI
|-- Core
|   |-- GameModes
|   `-- Player
|-- Data
|   |-- Items
|   |-- Mechs
|   |-- Missions
|   `-- Pilots
|-- Gameplay
|   |-- Equipment
|   |-- Inventory
|   `-- Statistics
|-- Input
|-- Maps
`-- UI
    |-- Components
    |-- Debug
    |-- HUD
    |-- Screens
    |-- Styles
    `-- ViewModels
```

- `UI/Components` contains reusable controls and composed UI elements.
- `UI/Screens` contains full activatable screens.
- `UI/HUD` contains runtime gameplay HUD widgets.
- `UI/Styles` contains Common UI styles, fonts, brushes, and design tokens.
- `UI/ViewModels` contains Blueprint-derived view models and related assets.
- `UI/Debug` contains the UI laboratory and development-only tools.
- Feature-specific gameplay assets belong to their feature folder rather than
  being placed in a generic catch-all folder.

Do not create folders named `Misc`, `Other`, `Temp`, or `NewFolder`.

## 5. Unreal Asset Naming

Use PascalCase after the prefix. Names should describe purpose rather than
appearance alone.

| Asset Type | Prefix | Example |
|---|---|---|
| Widget Blueprint | `WBP_` | `WBP_UIRoot` |
| Activatable screen | `WBP_Screen_` | `WBP_Screen_Inventory` |
| Reusable UI component | `WBP_Component_` | `WBP_Component_ItemTile` |
| HUD widget | `WBP_HUD_` | `WBP_HUD_HeatMeter` |
| Debug widget | `WBP_Debug_` | `WBP_Debug_UILab` |
| Blueprint class | `BP_` | `BP_ArsenalGameMode` |
| Blueprint interface | `BPI_` | `BPI_ItemSource` |
| Blueprint function library | `BPFL_` | `BPFL_UIFormatting` |
| Data Asset | `DA_` | `DA_Weapon_Laser` |
| Primary Data Asset | `PDA_` | `PDA_Mech_Light` |
| Data Table | `DT_` | `DT_ItemBalance` |
| Curve Table | `CT_` | `CT_StatProgression` |
| Structure | `ST_` | `ST_ItemDisplayData` |
| Enumeration | `E_` | `E_ItemRarity` |
| View Model asset/class | `VM_` | `VM_Inventory` |
| Input Action | `IA_` | `IA_UI_Back` |
| Input Mapping Context | `IMC_` | `IMC_UI` |
| Common UI style | `Style_` | `Style_Button_Primary` |
| Material | `M_` | `M_MechPaint` |
| Material instance | `MI_` | `MI_MechPaint_Blue` |
| Material function | `MF_` | `MF_UI_Scanline` |
| Texture | `T_` | `T_UI_ItemFrame` |
| Static Mesh | `SM_` | `SM_MechPlatform` |
| Skeletal Mesh | `SK_` | `SK_Mech_Light` |
| Sound Cue | `SC_` | `SC_UI_Confirm` |
| Sound Wave | `S_` | `S_UI_Hover` |
| Level | `L_` | `L_Startup` |

Avoid redundant names such as `WBP_WidgetInventoryWidget`. Do not encode asset
folder names, version numbers, or developer initials into asset names.

## 6. C++ Naming and Layout

Follow Epic's Unreal C++ coding standard.

- Unreal class prefixes (`U`, `A`, `F`, `E`, `I`, and `T`) are required.
- Public headers belong in `Source/ProjectArsenal/Public`.
- private headers and implementation files belong in
  `Source/ProjectArsenal/Private`.
- Organize Public and Private with matching feature folders.
- One primary reflected class or structure per file.
- File names match the primary type without its Unreal prefix where practical.

Planned source layout:

```text
Source/ProjectArsenal
|-- Public
|   |-- Core
|   |-- Gameplay
|   `-- UI
`-- Private
    |-- Core
    |-- Gameplay
    `-- UI
```

Project classes use the `Arsenal` name when a generic type name would collide or
be ambiguous, for example `UArsenalActivatableWidget`.

Avoid abbreviations unless they are standard Unreal or project terms. Prefer
`InventoryComponent` over `InvComp`.

## 7. C++ and Blueprint Responsibilities

### C++ owns

- Authoritative gameplay state
- Inventory and equipment operations
- Validation rules and failure reasons
- Statistics calculations
- Save-game data and migration
- Asynchronous operations
- Reusable base widget behavior
- Screen and UI-layer contracts
- Presentation models and formatting helpers
- Automated tests

### Blueprints own

- Widget hierarchy and screen composition
- Visual styling
- Timeline and widget animations
- Presentation-focused sound effects
- Camera and preview-scene choreography
- Binding configured assets to exposed C++ properties
- Small presentation decisions that do not alter authoritative state

### Boundary rule

A widget may request an action, such as equipping an item. The equipment system
validates and performs the request, then emits a result or state-change event.
The widget reacts to that result. The widget must not directly rewrite inventory
or equipment state.

Do not place core gameplay calculations in Blueprint widgets.

## 8. UI Architecture

Project Arsenal uses a layered UI:

```text
Gameplay and persistence systems
             |
Presentation state and commands
             |
Reusable UI components
             |
Activatable screens
             |
Root UI layout and layer stacks
```

The root layout will ultimately contain:

```text
Root UI Layout
|-- Main Screen Stack
|-- Modal Stack
|-- Notification Layer
|-- Loading Layer
`-- Debug Layer
```

### Widget rules

- Prefer Common UI base classes for navigable screens and buttons.
- Full screens are activatable widgets.
- Reusable list entries must correctly handle recycled entry data.
- Bind delegates during initialization or activation and unbind them at the
  corresponding lifecycle boundary.
- Avoid widget `Tick` by default.
- Avoid raw UMG property bindings for frequently evaluated values.
- Cache widget references instead of repeatedly searching the widget tree.
- Expose only the properties designers need.
- Every interactive control needs visible focused and disabled states.
- Drag-and-drop must have a non-drag controller and keyboard alternative.

### Required presentation states

Each substantial screen must consider:

- Loading
- Ready
- Empty
- Disabled
- Error
- Confirmation

Not every state requires a separate widget, but every applicable state must have
defined behavior.

## 9. Input and Focus

- Enhanced Input owns gameplay actions and remappable player input.
- Common UI owns UI action routing, screen activation, and focus navigation.
- UI actions use the `IA_UI_` prefix.
- UI mapping contexts use the `IMC_UI` naming family.
- Accept and Back behavior must be consistent across all screens.
- Opening a modal traps focus inside it.
- Closing a modal restores focus to the initiating control when possible.
- Each screen declares a sensible initial focus target.
- Empty or refreshed lists must recover focus without creating a dead end.
- Input prompts respond to the active input method.

Mouse-only hover behavior must never contain essential information or actions.

## 10. Gameplay Tags

Gameplay Tags use a hierarchical namespace and PascalCase segments.

```text
Arsenal.Item.Category.Weapon
Arsenal.Item.Category.Equipment
Arsenal.Item.Rarity.Common
Arsenal.Equipment.Slot.LeftArm
Arsenal.Equipment.Slot.RightArm
Arsenal.Equipment.Slot.Shoulder
Arsenal.UI.Layer.Game
Arsenal.UI.Layer.Modal
Arsenal.UI.Layer.Notification
Arsenal.UI.Action.Confirm
Arsenal.UI.Action.Back
```

Rules:

- All project tags begin with `Arsenal`.
- Use tags for extensible categories, compatibility, and queries.
- Use enums for small closed sets with fixed code behavior.
- Do not compare gameplay tags as strings.
- Add tags to the central project configuration rather than constructing them
  dynamically in widgets.

## 11. Data and References

- Static item, mech, pilot, and mission definitions use Data Assets.
- Runtime instances store mutable state such as quantity, durability, upgrades,
  and unique identifiers.
- Use soft references for large or optional presentation assets that may be
  loaded asynchronously.
- Avoid hard references from common UI foundations to feature-specific assets.
- UI-facing text uses `FText`, not `FString`.
- Units, percentages, signs, dates, and durations are formatted in a dedicated
  presentation layer.
- Do not assemble localizable sentences through string concatenation.

## 12. Accessibility and Localization

Every completed screen must support:

- Mouse, keyboard, and gamepad operation
- A clearly visible focus indicator
- Information that is not communicated through color alone
- Stable behavior at supported UI scales
- Reduced-motion behavior when animation is nonessential
- Text expansion without critical clipping

All player-facing text must be localization-ready. Temporary debug text is the
only exception.

## 13. Logging and Diagnostics

- Create project-specific log categories instead of relying on `LogTemp`.
- Log state transitions and failures, not routine per-frame activity.
- Validation failures should include a developer-facing reason and a
  player-facing result where appropriate.
- Development-only UI diagnostics belong in `/UI/Debug`.
- Debug features must not be required for normal gameplay behavior.

## 14. Testing and Validation

Test behavior at the lowest practical layer:

- C++ automation tests for calculations, validation, filtering, and persistence
- UI smoke tests for critical navigation paths
- Manual checks for focus, input-method switching, animation, and layout
- Large generated datasets for inventory performance and list virtualization

Before considering a UI feature complete, verify:

1. Its normal workflow.
2. Empty and invalid states.
3. Mouse, keyboard, and gamepad operation.
4. Focus entry, movement, restoration, and exit.
5. Save/load behavior when applicable.
6. No unnecessary ticking or repeated expensive work.
7. No warnings or errors during the tested workflow.

## 15. Git Workflow

- `main` remains stable and should represent integrated work.
- New work begins from an up-to-date `main`.
- Feature branches use `agent/<short-description>` for Codex-assisted changes.
- Keep commits small, intentional, and focused on one implementable piece.
- Use imperative commit subjects, for example
  `Add project development standards`.
- Unreal assets (`.uasset` and `.umap`) are stored through Git LFS.
- Generated files, caches, solutions, and local IDE state are not committed.
- Inspect configuration changes for generated security tokens before every
  public push.
- Use draft pull requests while a learning milestone is still being reviewed.
- Merge only after the relevant validation is complete.

Do not combine unrelated refactors, formatting, and feature work in one commit.

## 16. Definition of Done

A project piece is complete when:

- The agreed behavior works.
- Responsibilities follow this document.
- Naming and file placement are consistent.
- Applicable input methods work.
- Applicable loading, empty, disabled, and error states are handled.
- Accessibility and localization requirements were considered.
- Relevant checks pass.
- No new warnings, errors, secrets, or generated files are introduced.
- The change is documented when it creates a new convention.
- The work is committed and reviewed as a focused change.

## 17. Learning Notes

Each milestone should record:

- What was built
- Why the architecture was chosen
- Alternatives considered
- Unreal-specific behavior discovered
- Bugs encountered and their causes
- Performance or accessibility findings
- What should change in the next iteration

These notes will later support the portfolio case study and technical
walkthrough.
