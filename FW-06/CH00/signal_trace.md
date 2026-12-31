Written answers added after the lab runs. These are NOT pre-run predictions.

Signal: q
1. Declaration: core has "output reg q".
2. Driver: cleared when rst_n=0; loads d on posedge clk when we=1.
3. Wrapper: assign pin = q.
4. Observation: nominal.trace shows q=1, pin=1 at t=25.
First unsupported link: nothing shows a software write or address decode producing "we".
The board pin is also unproven (no XDC, no board). Evidence: MODEL.
