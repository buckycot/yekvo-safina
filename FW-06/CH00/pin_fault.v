module core(input clk, input rst_n, input we, input d, output reg q);
  always @(posedge clk or negedge rst_n)
    if (!rst_n) q <= 1'b0; else if (we) q <= d;
endmodule

// MODEL address decode: a bus write to PIN_ADDR drives we and d
module decode(input bus_we, input [31:0] addr, input [31:0] wdata, output we, output d);
  localparam [31:0] PIN_ADDR = 32'h00000010;
  assign we = bus_we && (addr == PIN_ADDR);
  assign d = wdata[0];
endmodule

module wrapper(input clk, input rst_n, input bus_we, input [31:0] addr, input [31:0] wdata, output pin);
  wire we, d, q;
  decode dec(.bus_we(bus_we), .addr(addr), .wdata(wdata), .we(we), .d(d));
  core u(.clk(clk), .rst_n(rst_n), .we(we), .d(d), .q(q));
  assign pin = 1'b0;
endmodule

// tb stands in for software: each task call is one store on the bus (no CPU is modelled)
module tb;
  reg clk=0, rst_n=0, bus_we=0; reg [31:0] addr=0, wdata=0; wire pin;
  wrapper w(.clk(clk), .rst_n(rst_n), .bus_we(bus_we), .addr(addr), .wdata(wdata), .pin(pin));
  always #5 clk = ~clk;
  task store(input [31:0] a, input [31:0] v);
    begin bus_we=1; addr=a; wdata=v; #10 bus_we=0; addr=0; wdata=0; end
  endtask
  initial begin
    $monitor("t=%0t rst_n=%b bus_we=%b addr=%h wdata0=%b we=%b q=%b pin=%b", $time, rst_n, bus_we, addr, wdata[0], w.we, w.q, pin);
    #12 rst_n=1;
    #10 store(32'h00000014, 32'h1);   // wrong address: q must not change
    #10 store(32'h00000010, 32'h1);   // decoded address
    #20 $finish;
  end
endmodule
