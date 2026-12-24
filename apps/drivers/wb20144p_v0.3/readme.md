WB20144P driver notes
=====================

1. Enable the driver from the board configuration:

   - `KB_WB20144P_DRIVER`
   - `KB_WB20144P_DRIVER_COUNT`
   - `KB_WB20144P_LEDS`

2. `KB_WB20144P_LEDS` uses the flat channel format:

   ```c
   { driver, R, G, B }
   ```

   `driver` is the cascaded chip index. `R`, `G`, and `B` are grayscale
   offsets in the 144-byte framebuffer, usually written with the helpers from
   `wb20144p.h`, such as `GRID1_SEG1`.

3. RGB matrix integration calls the public API:

   - `wb20144p_init_drivers()`
   - `wb20144p_set_color()`
   - `wb20144p_set_color_all()`
   - `wb20144p_flush()`
   - `wb20144p_shutdown()`
   - `wb20144p_exit_shutdown()`

4. The driver sends each cascaded WB20144P chain as one continuous SPI burst.
   Shutdown sends an all-zero `0xA5` sleep frame followed by an all-zero `0xA1`
   cascade-off frame, matching the uploaded simplified reference.
