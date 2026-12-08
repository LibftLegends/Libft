# BMP image operation boundaries

Each case below asserts a separate [BMP image operation](../../Modules/BMP/bmp.cpp) and comes from checking the [BMP test bodies](../../Test/Test/test_bmp.cpp) against the [initial ledger](bmp.md). Use normally initialized objects and small valid images. For rejected mutations, compare an exact existing image before and after the call. For capped loads, the usual valid image must fit both the encoded-file and decoded-pixel size limits.

| ID | Independent case | Expected outcome |
|---|---|---|
| BMP-BD-01 | Crop zero width | Use an in-bounds origin and positive height. Require FT_ERR_OUT_OF_RANGE and unchanged pointer, dimensions and bytes. |
| BMP-BD-02 | Crop zero height | Use an in-bounds origin and positive width. Require FT_ERR_OUT_OF_RANGE and unchanged image. |
| BMP-BD-03 | Crop origin y equals height | With all other coordinates and sizes valid, require FT_ERR_OUT_OF_RANGE and unchanged image. |
| BMP-BD-04 | Crop width overhang | Use a strictly in-bounds origin and width greater than the remaining columns. Require FT_ERR_OUT_OF_RANGE and unchanged image. |
| BMP-BD-05 | Crop height overhang | Use a strictly in-bounds origin and height greater than the remaining rows. Require FT_ERR_OUT_OF_RANGE and unchanged image. |
| BMP-BD-06 | Resize zero height | Keep width positive on a populated image. Require FT_ERR_OUT_OF_RANGE and unchanged image. |
| BMP-BD-07 | Resize above decoded storage limit | Request dimensions whose product exceeds the hard limit with a small initialized source. Assert FT_ERR_OUT_OF_RANGE and zero replacement allocation attempts. |
| BMP-BD-08 | Resize to identical dimensions | Require success with pointer, dimensions and every byte retained. Observe zero replacement allocation attempts. |
| BMP-BD-09 | Empty fill | Call fill on an initialized zero-pixel image. Require success and preservation of empty fields. |
| BMP-BD-10 | Empty horizontal flip | Call flip_horizontal on an initialized zero-pixel image. Require success and preservation of empty fields. |
| BMP-BD-11 | Empty vertical flip | Call flip_vertical on an initialized zero-pixel image. Require success and preservation of empty fields. |
| BMP-BD-12 | Empty grayscale | Call grayscale on an initialized zero-pixel image. Require success and preservation of empty fields. |
| BMP-BD-13 | Empty invert | Call invert_colors on an initialized zero-pixel image. Require success and preservation of empty fields. |
| BMP-BD-14 | Empty brightness adjustment | Call adjust_brightness with a small nonzero delta on an initialized zero-pixel image. Require success and preservation of empty fields. |
| BMP-BD-15 | Default alpha for fill | Omit the alpha argument on a populated RGBA image. Verify every pixel receives the requested channels and alpha 255. |
| BMP-BD-16 | Default packing for RGB import | Omit has_alpha when importing two RGB pixels. Require exact channel bytes and alpha 255 for both pixels. |
| BMP-BD-17 | Encode empty image | Pass a caller buffer and seeded written count to an initialized empty image. Require FT_ERR_INVALID_ARGUMENT, zero count and untouched buffer. |
| BMP-BD-18 | Memory input at exact caller file-size cap | Decode a known valid 62-byte image with maximum equal to its actual length. Require correct dimensions and pixels. |
| BMP-BD-19 | File input at exact caller file-size cap | Open a test-owned regular file with a valid 62-byte image and maximum equal to measured file length. Require decode success, correct pixels and a closed stream. |
| BMP-BD-20 | Odd-width horizontal flip | Use three distinct RGBA columns. Verify a complete reversal and byte-for-byte unchanged center pixel. |

The current crop test already exercises an origin x equal to image width. The populated resize test already checks zero width. The empty-image resize test already checks the absence of source pixels. The encoded-size helper's final UINT32_MAX comparison is dominated by the earlier 10 MiB limit, so no oversized allocation or fabricated image state is needed to exercise that check.

**Count.** 20 additional ordinary cases.
