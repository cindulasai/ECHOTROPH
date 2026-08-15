# UI and Accessibility Contract

## Separation

The editor never owns or directly mutates DSP state. Parameter gestures use the host parameter
protocol; commands enter a bounded prepared command channel; visuals consume snapshots/events. The
audio result is identical with the editor closed, open, resized, slowed, or overflowing events.

## Essential layout

At every supported size/scale the organism selector, Living Memory, eight macros, Hold, Root/Trace
state, Mix, bypass, and safety/input/output status remain visible and reachable. Advanced traits may
move into an inspector but retain keyboard access. Minimum target is 36×36 logical pixels.

## Semantics

Every interactive component exposes role, accessible name, current value/text/unit, default/reset,
enabled/disabled state, focus, keyboard increment/decrement and direct entry when appropriate. The
Living Memory surface exposes axes and a keyboard-navigable node list with pin action. Dynamic
announcements are rate-limited and prioritize errors/safety/record state over meter values.

## Visual language

Color never carries state alone. Focus, selection, pin, recording, safety, and bypass use at least
two of text, icon/shape, stroke/pattern, or position. Normal text meets 4.5:1 contrast. Fixed palette
tests cover default, high contrast, and common color-vision simulations.

## Motion and scaling

Reduced Motion disables travel, particles, parallax, repeated pulses, and large interpolation; it
retains short state fades and static read/capture indicators. Layout remains usable at 75–200% and
host content-scale changes. Focus cannot be moved under an overlay or clipped offscreen.

