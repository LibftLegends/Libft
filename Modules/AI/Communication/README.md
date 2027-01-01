# AI/Communication

ai_broadcast shares a sighting with ft_ai_listener records within a circular range. The sender and observers with newer information are skipped. Start cursor at zero. A full memory stops at the failed listener. Retry with the same roster, positions and cursor after making room. The original observation time and lifetime travel with the message.

See [communication.hpp](communication.hpp) for signatures. Build with `make AI/Communication` and run `make test-AI-Communication`.
