# Input

Device adapters consume snapshots supplied by a host. They borrow an initialized
[ft_input](../Engine/Input/README.md) for a single call. Submit on its owning
thread, once per device update. Bind the resulting codes with the same device
and instance. Disconnect that instance on removal or loss of focus and resample
when it returns. None of the adapters polls hardware or retains pointers.

- [Keyboard](Keyboard/README.md) maps physical keys and modifier chords.
- [Mouse](Mouse/README.md) maps buttons, wheel directions and canvas positions.
- [Controller](Controller/README.md) applies dead zones and maps buttons and analog axes.
- [Touch](Touch/README.md) maps multiple fingers to canvas controls.
