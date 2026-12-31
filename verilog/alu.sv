module alu(
    input logic [15:0] input_a,
    input logic [15:0] input_b,
    input logic [4:0] control_bits,
    input logic EN,
    input logic clk,
    output logic [15:0] result,
    output logic cout,
    output logic [4:0] flags


);

    always_ff @(posedge clk)
        begin
            if(EN)
                begin
                if(control_bits == 0) {cout,result} <= input_a + input_b;
                else if(control_bits == 1) {cout,result} <= input_a - input_b;

                // set carry for all logical operations
                else if(control_bits == 2) {cout,result} <= {1'b0,input_a & input_b};
                else if(control_bits == 3) {cout,result} <= {1'b0,input_a | input_b};
                else if(control_bits == 4) {cout,result} <= {1'b0,input_a ^ input_b};
                else if(control_bits == 5) {cout,result} <= {1'b0,~input_a};
            end
        end
        //update flags
        //zero flag
    assign flags[0] = (result == 0);
        //carry
    assign flags[1] = cout;
        //negative
    assign flags[2] = result[15];
        //overflow
    assign flags[3] = 0;
    assign flags[4] = 0;


endmodule



