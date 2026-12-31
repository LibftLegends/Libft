# Input/Touch

Call `input_touch_sample` once per update with the complete active list of
`ft_touch_contact` values and `ft_touch_region` controls. The initialized
renderer converts window positions to canvas pixels. Points outside the
viewport are ignored. Each half-open rectangle activates its code while
any finger is inside it. Overlaps can activate several controls. Send an
empty list on cancellation, including when the window is suspended.

For example, bind code 10 on touch instance 1 and pass a region
`{{0, 0, 64, 64}, 10U}` for the top left 64 pixels in each dimension.
The control releases when the last finger leaves. IDs need only be unique
within the snapshot. Reordering contacts does not create edges.

Null arrays with nonzero counts, duplicate IDs and nonpositive extents
return FT_ERR_INVALID_ARGUMENT. More than 32 contacts or 128 regions
returns FT_ERR_OUT_OF_RANGE. Mapping failures propagate. Errors leave the
previous action state intact.

See the [parent guide](../README.md) for ownership and disconnect handling.
Build with `make Input/Touch` and run `make test-Input-Touch`.
