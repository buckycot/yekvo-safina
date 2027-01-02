Written answers added after the lab runs. These are NOT pre-run predictions.

Signal: q
1. Software operation (MODEL): a bus store, written by the testbench task "store". No CPU or compiled program is modelled.
2. Address decode: decode asserts we only when bus_we=1 and addr=0x00000010; d = wdata[0].
3. State: core has "output reg q", cleared when rst_n=0, loads d on posedge clk when we=1.
4. Wrapper: assign pin = q.
5. Observation: nominal.trace shows the store to 0x14 leaves q=0, and the store to 0x10 gives q=1, pin=1 at t=45.
First unsupported link: nothing shows that a real CPU store reaches this decode on EduRV-32 (address map, bus and CPU are OPEN).
The board pin is also unproven (no XDC, no board). Evidence: MODEL.
