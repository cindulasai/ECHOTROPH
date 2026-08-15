# Research 06 — Interface, Accessibility, and Visual Feedback

**Verified:** 2026-08-15

## 1. Evidence translated into requirements

JUCE's [AccessibilityHandler](https://docs.juce.com/master/classjuce_1_1AccessibilityHandler.html)
wraps components so VoiceOver and Narrator can inspect hierarchy, role, state, actions, and values.
Every custom ECHOTROPH control therefore needs an explicit role, title, help, value interface, and
supported actions rather than assuming a painted control is accessible.

Apple's [accessibility guidance](https://developer.apple.com/design/human-interface-guidelines/accessibility/)
recommends intuitive, perceivable, adaptable interaction, 4.5:1 text contrast for normal text,
non-color state cues, and larger readable text. ECHOTROPH applies these native-app principles on
both platforms and uses automated contrast tests for the fixed palette.

Apple's [motion guidance](https://developer.apple.com/design/human-interface-guidelines/motion)
states that motion should communicate status/feedback, remain brief, and be optional. WCAG 2.2
adds reduced interaction animation and flash guidance in the
[W3C recommendation](https://www.w3.org/TR/WCAG22/). The memory display therefore has a Reduced
Motion mode and never uses flashing as a musical event indicator.

Steinberg's content-scale and automation rules require live scale updates and accurate parameter
string/plain conversions. All macro values show human units and remain editable without dragging.

## 2. Interaction decisions

- The default task is one screen: select organism, play, move Memory/Temper, adjust Activity/Mix.
- The central two-axis surface also has separate numeric X/Y editing and arrow-key movement.
- Memory nodes are selectable objects, not a purely decorative waveform. Keyboard focus moves by
  recency; screen-reader text describes age, salience, level, and pin state.
- Knobs support drag, wheel, arrows, Page Up/Down, Home/default, End/maximum, direct text entry,
  and double-click reset. Fine adjustment is a modifier, never the only route to a value.
- Right-click menus are duplicated by a visible Traits/More route and keyboard menu key.
- Undo covers the latest parameter gesture, memory pin, organism change, preset load, and destructive
  looper command where feasible.

## 3. Visual feedback contract

Audio sends fixed-size POD events to a bounded SPSC queue. Events include memory-frame creation,
pin state, organism voice/read start/end, Root head, safety gain, and input/output envelopes. The UI
may drop events but never invent audio state. It reconstructs a lossy view from periodic snapshots
so reopening the editor does not require audio-thread history transfer.

No animation callback, FFT for display, image allocation, font operation, or UI lock runs on the
audio thread. The UI refresh controller measures paint time and automatically reduces event detail
before it reduces frame rate. The audio result is invariant whether the editor is open or closed.

## 4. Layout and scaling gates

- Reference canvas: 1100×720 logical pixels; minimum 825×540; maximum 1760×1152.
- Functional at 75, 100, 125, 150, 175, and 200 percent scale.
- Minimum normal text 12 logical pixels at 100%; primary values 14 or greater.
- Minimum interactive bounds 36×36 logical pixels; primary stage actions target 44×44.
- No clipped labels in English at 200%; layout reserves later localization expansion.
- At minimum size the Traits panel closes before essential controls shrink.

## 5. Visual identity

ECHOTROPH is not a pedal drawing and not a generic neon particle field. The “biological” idea comes
from branching memory relationships and controlled growth. Typography and controls remain precise
enough for engineering work. Colors are provisional until automated contrast evaluation:

| Role | Provisional color | Secondary non-color cue |
|---|---|---|
| Background | `#101416` | — |
| Primary text | `#F0EBDD` | weight/size |
| Memory | `#59C3C3` | circle/node |
| Activity | `#E5A84B` | pulse/short dash |
| Feral | `#C386D8` | branching/rough line |
| Stable | `#81A86B` | straight/solid line |
| Warning | `#FF786B` | triangle + text |

## 6. Usability evidence

The first-use study is task-based, not a beauty vote. Ten participants receive a dry Lyra recording
and no manual. Targets:

- 8/10 produce an audible intentional transformation within 60 seconds;
- 8/10 save a scene within 3 minutes;
- 8/10 can explain Memory versus Temper after using each once;
- 9/10 can return to dry-safe output within 10 seconds;
- no participant mistakes decorative state for a parameter or loses audio through an unclear mode.

An expert pass evaluates automation readability, value entry, preset comparison, mono checking,
CPU visibility, and long-session visual fatigue.
