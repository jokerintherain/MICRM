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
    logic dz = 1'b0;
    always_ff @(posedge clk)
        begin
            if(EN)
                begin
                //add/add immediate instruction
                if(control_bits == 0) {cout,result} <= input_a + input_b;
                // sub/sub immediate instruction
                else if(control_bits == 1) {cout,result} <= input_a - input_b;

                // set carry to 0 for all logical operations
                //bitwise and instruction
                else if(control_bits == 2) {cout,result} <= {1'b0,input_a & input_b};
                //bitwise or instruction
                else if(control_bits == 3) {cout,result} <= {1'b0,input_a | input_b};
                //bitwise xor instruction
                else if(control_bits == 4) {cout,result} <= {1'b0,input_a ^ input_b};
                //bitwise NOT instruction
                else if(control_bits == 5) {cout,result} <= {1'b0,~input_a};
                //multiplication instruction
                else if(control_bits == 6) {cout,result} <= {(input_a*input_b > 32'hFFFF),input_a*input_b};
                else if(control_bits == 7)
                    begin
                        //check for division by zero
                        if(input_b == 0) dz <= 1; //special reg to store the flag
                        else
                            begin
                                dz <= 0;
                                {cout,result} <= {1'b0,input_a/input_b};
                            end
                    end
                //logical right shift
                else if(control_bits == 8) {cout,result} <= {input_a[0], input_a >> 1};
                //logical left shift
                else if(control_bits == 9) {cout,result} <= {input_a[15],input_a << 1};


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
    assign flags[4] = dz;


endmodule



