# CPP_class

The `CPP_class` module contains lifecycle-managed C++ utility classes used across the library: strings, big numbers, files/streams, byte buffers, and bitsets.

## Strings

- `ft_string` - Owning mutable string with lifecycle, assignment, append, comparison, indexing, conversion to `const char *`, `c_str`, `data`, `size`, `empty`, `find`, `erase`, `push_back`, `back`, `resize_length`, `substr`, `from_error`, error getters, and optional thread safety. `assign(const ft_string &)` replaces the text of an initialized string, reusing its buffer when possible and preserving its text if growth fails.
- `ft_string_proxy` - Error-propagating proxy returned by string concatenation operators. It supports chained `operator+`, conversion to `ft_string *`, and `get_error`.
- Free string operators - `operator+` overloads combine `ft_string`, `ft_string_proxy`, C strings, and characters; comparison overloads compare C strings with `ft_string`.

## Big Numbers

- `ft_big_number` - Arbitrary-size integer with explicit initialization, arithmetic and comparisons, base conversion, modular exponentiation, and optional thread safety. Call `initialize()` before using a number as an operand or mutating it. Assignment from a valid number or arithmetic result can initialize the destination. Query the last error on an initialized or destroyed instance with `get_error()` or `get_error_str()`.
- `ft_big_number_proxy` - Error-propagating arithmetic proxy with arithmetic operators, conversion to `ft_big_number *`, and `get_error`.
- `big_number_from_hex_string` accepts a single optional sign, an optional `0x` or `0X` prefix, and at least one hexadecimal digit. Delete the returned value when done. A parse or digit allocation error leaves the returned value at zero. The overload with `error_out` reports the status even if allocation of the result object fails and the function returns null.

## Files and Streams

- `ft_file` - Lifecycle wrapper around a file descriptor. Call `initialize()` before opening a file or using descriptor operations. `close()` releases the descriptor and keeps the wrapper initialized for another open. `destroy()` releases the descriptor and optional mutex. `is_initialised()` is available in every lifecycle state.
- `ft_istream` - Abstract lifecycle input stream with `read`, error accessors, and optional thread safety.
- `ft_fd_istream` - `ft_istream` implementation that reads from a file descriptor.
- `ft_istringstream` - `ft_istream` implementation that reads from in-memory string data.
- `ft_ofstream` - Output stream wrapper for writing files.
- `ft_file_stream` - File stream abstraction for read/write style workflows.
- `ft_stringbuf` - String-backed stream buffer.

## Buffers, Bitsets, and Utility Types

- `DataBuffer` - Lifecycle serialization buffer backed by `ft_vector<uint8_t>`. It exposes `clear`, `size`, `data`, `tell`, `seek`, `good`, `bad`, stream-style `operator<<`/`operator>>`, error accessors, and optional thread safety. Failed reads leave the cursor at the start of the record. `destroy()` releases backing storage.
- `data_buffer_proxy` - Error-propagating proxy for chained `DataBuffer` stream operators.
- `ft_bitset` - Lifecycle dynamic bitset with `set`, `reset`, `flip`, `test`, `size`, and `clear`. Pass a valid acquisition flag to `lock()` and release any acquired lock before the destructor runs. Finish concurrent operations before moving or destroying a bitset or disabling thread safety. Explicit destruction or disabling thread safety returns `FT_ERR_THREAD_BUSY` while the mutex is held. A move returns `FT_ERR_THREAD_BUSY` if the calling thread already holds the source lock.
All lifecycle classes in this module use explicit `initialize`/`destroy` flows and expose `move(...)` instead of returning lifecycle objects by value.
