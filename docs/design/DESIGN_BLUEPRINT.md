# Design excellence blueprint | draft 0.1

Owner mandate: exceptional aesthetics, fluidity and professional feel. No final direction selected.

## Creative exploration (proposed)
A. Obsidian: graphite, emerald, cinematic automotive identity.
B. Precision: restrained light architectural surfaces, editorial typography and imagery.
C. Atelier: premium dark navigation shell plus refined light operations workspace.
Atelier was recommended in discussion, not approved. Explore at least three coherent directions using real representative fleet and rental workflows, not isolated attractive screens. Include full overview, fleet/inspector, rentals/booking and compact layouts; compare legibility, density, navigation, identity and feasibility. No external paid design services without approval.

## System requirements for review
- Semantic color tokens, typography scale, consistent icons, spacing, layout, focus, component states, visual hierarchy, accessible contrast; no decorative clutter.
- Preserve keyboard navigation, accessible names, reduced-motion behavior, clear error/empty/loading/disabled/success states. No animation may delay domain state or imply success.
- Consistent licensed vehicle photos or honestly labelled illustrations; retain asset credits. Reference photos never imply actual rental units.
- Proposed command palette, resizable contextual inspectors, availability timeline, light/dark/system themes, contextual feedback. Prototype before committing to implementation.
- Proposed motion: 70–90 ms press, 100–140 hover, 140–180 tab, 180–220 workspace, 200–260 inspector/sidebar; reduced motion immediate. Benchmark actual Qt app; durations are not measured.
- Proposed performance: 60 FPS at 60 Hz (16.7 ms frame budget), ordinary feedback within 100 ms, test 8 GB/integrated graphics. Define exact measurement methodology and representative hardware before claiming attainment.
- Validate wide/compact window sizes 1500x860 and 1280x720 plus scaling, keyboard, contrast, long strings, full fleet scrolling and error paths. Compare approved reference against actual Qt captures. User approves visual direction and final quality.

Existing reusable primitives: DesignTokens.qml, PrecisionPrimaryButton.qml, WorkspaceNavButton.qml, MotionPolicy, Lucide assets. Preserve source-level tests and existing reduced-motion policy; avoid a rewrite without evidence.

## Baseline reconciliation input
[VISUAL_BASELINE_AUDIT.md](VISUAL_BASELINE_AUDIT.md) records the eight reviewed screenshots, current motion values, token coverage and local asset provenance. VD-01 through VD-08 inform D0/D1, not a preselected visual direction or approved product change.

## D0-01 research input
[Comparative design research](COMPARATIVE_DESIGN_RESEARCH.md) accepted for research scope. Draft rubric and targets await D0-02 owner approval. No final theme or typography selected.

## D0-02 approval candidate
[MASTER_DESIGN_BRIEF.md v0.1](MASTER_DESIGN_BRIEF.md) contains the proposed creative requirements, comparison deliverables, rubric and measurable targets. It supersedes earlier draft suggestions only if approved. No final design selected.

## Approved brief
Master design brief v0.1 explicitly approved on 2026-12-11. Its quality criteria and performance targets govern exploration and later evidence gates. No final visual direction selected.
