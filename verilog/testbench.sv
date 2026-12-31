module tb;
    reg [15:0] a;
    reg [15:0] b;
    reg clk, enable;
    reg [4:0] control_bits;
    wire [15:0] result;
    wire cout;
    wire [4:0] flags;

    initial clk = 0;
    always #5 clk = ~clk;

    alu test_alu(
        .input_a(a),
        .input_b(b),
        .control_bits(control_bits),
        .clk(clk),
        .EN(enable),

        .result(result),
        .cout(cout),
        .flags(flags)


    );
    initial
        begin
            a = 3; b = 5; control_bits = 1; enable = 1;
            @(posedge clk);
            #1;
            $display("A = %d, B = %d, result = %d, cout = %b, flags = %b contorl = %d, en = %b, clk = %b",a,b,result,cout,flags,control_bits,enable,clk);


            $finish;
        end

endmodule


