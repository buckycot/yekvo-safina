module core(input clk, input rst_n, input we, input d, output reg q);
  always @(posedge clk or negedge rst_n)
    if (!rst_n) q <= 1'b0; else if (we) q <= d;
endmodule

module wrapper(input clk, input rst_n, input we, input d, output pin);
  wire q;
  core u(.clk(clk), .rst_n(rst_n), .we(we), .d(d), .q(q));
  assign pin = 1'b0;
endmodule

module tb;
  reg clk=0, rst_n=0, we=0, d=0; wire pin;
  wrapper w(.clk(clk), .rst_n(rst_n), .we(we), .d(d), .pin(pin));
  always #5 clk = ~clk;
  initial begin
    $monitor("t=%0t rst_n=%b we=%b d=%b q=%b pin=%b", $time, rst_n, we, d, w.q, pin);
    #12 rst_n=1; #10 we=1; d=1; #10 we=0; d=0; #20 $finish;
  end
endmodule
