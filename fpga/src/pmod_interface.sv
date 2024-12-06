//////////////////////////////////////////////////////////////////////////////////
// 
// PMOD Interface Logic
//
//////////////////////////////////////////////////////////////////////////////////

module pmod_interface #(
    parameter int SYSTEM_CLK_FREQ      = 100, // system clock frequency, in MHz
    parameter int PULSE_WIDTH_PER_INCH = 147  // pulse width per inch, in microseconds   
)(
    input  logic       clk,     // system clock
    input  logic       reset_n, // asynchronous reset
    input  logic       pw,      // pulse width (PW) input from sensor
    output logic [7:0] distance // distance output (cm) - to be written in registers 
);

logic [ 7:0] inch_counter;   // counter containing number of calculated inches
logic [15:0] period_counter; // counter containing number of system clock cycles that sum up to PULSE_WIDTH_PER_INCH time-wise
logic [15:0] distance_tmp;   // temporary distance signal
logic pulse_start;           // flag indicating pulse start
logic previous_pw;           // previous PW sample

always_ff @(posedge clk or negedge reset_n) begin
    if (~reset_n) begin
        previous_pw    <= 1'b0;
    end
    else begin
        previous_pw <= pw;
    end
end

always_ff @(posedge clk or negedge reset_n) begin
    if (~reset_n) begin
        distance_tmp   <= '0;
        pulse_start    <= 1'b0;
    end
    else begin
        if ((previous_pw == 1'b0) && (pw == 1'b1)) begin // identification of pulse rising edge (start)
            pulse_start  <= 1'b1;
            distance_tmp <= (inch_counter * 254) / 100; // inch to cm recalculation
        end
        else begin
            if ((previous_pw == 1'b1) && (pw == 1'b0)) begin // identification of pulse falling edge (stop)
                pulse_start <= 1'b0;
            end
        end
    end
end

always_ff @(posedge clk or negedge reset_n) begin
    if (~reset_n) begin
        period_counter <= '0;
        inch_counter   <= '0;
    end
    else begin
        if (pulse_start == 1'b1) begin // executing counters once pulse start is identified
            if (period_counter < (PULSE_WIDTH_PER_INCH * SYSTEM_CLK_FREQ - 1)) begin
                period_counter <= period_counter + 1;
            end
            else begin
                period_counter <= 16'b0;

                if ((previous_pw == 1'b0) && (pw == 1'b1)) begin // identification of pulse rising edge (start)
                    inch_counter <= 8'b0; // begining of pulse, setting inch counter to 0
                end
                else begin
                    inch_counter <= inch_counter + 1;
                end
            end
        end
    end
end

// Assign output
assign distance = distance_tmp[7:0];

endmodule
