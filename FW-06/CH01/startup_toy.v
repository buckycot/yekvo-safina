`timescale 1ns/1ns
module tb;
  parameter [31:0] RESET_PC = 32'h00000000;
  reg clk = 0, rst_ni = 0;
  reg [31:0] pc, a0;
  reg [31:0] rom [0:1];
  wire [31:0] instr = rom[pc[2]];
  always #5 clk = ~clk;
  always @(posedge clk or negedge rst_ni)
    if (!rst_ni) begin pc <= RESET_PC; a0 <= 0; end
    else if (instr == 32'h02A00513) begin a0 <= 42; pc <= pc + 4; end
    // 0000006F (jump to self): pc holds
  integer i;
  initial begin
    rom[0] = 32'h02A00513; rom[1] = 32'h0000006F;
    #12 rst_ni = 1;
  end
  initial for (i = 0; i < 5; i = i + 1) begin
    @(negedge clk);
    $display("t=%0t rst_ni=%b pc=%08h instr=%08h a0=%0d", $time, rst_ni, pc, instr, a0);
    if (i == 4) $finish;
  end
endmodule
