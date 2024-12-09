//////////////////////////////////////////////////////////////////////////////////
// 
// PMOD Interface Logic
//
//////////////////////////////////////////////////////////////////////////////////

`timescale 1 ps / 1 ps

module pmod_interface #(
    parameter int SYSTEM_CLK_FREQ_IN_MHZ = 100, // system clock frequency, in MHz
    parameter int PULSE_WIDTH_PER_INCH   = 147  // pulse width per inch, in microseconds
)(
    input  logic       clk,            // system clock
    input  logic       reset_n,        // asynchronous reset
    input  logic       pwm_i,          // pulse width (PW) input from sensor
    output logic [7:0] distance,       // distance output (inch)
    output logic       distance_valid  // distance output valid
);

// ----------------------------------------------------
// ----------- PWM Synchronization Chain --------------
// ----------------------------------------------------
(* ASYNC_REG = "TRUE" *) reg pwm_sync0, pwm_sync1, pwm_synchronized;

always_ff @(posedge clk) begin
    pwm_sync0        <= pwm_i;
    pwm_sync1        <= pwm_sync0;
    pwm_synchronized <= pwm_sync1;
end

wire pwm;
assign pwm = pwm_synchronized;

// ----------------------------------------------------
// ------------------- Main Logic ---------------------
// ----------------------------------------------------
logic pwm_ff;
logic pwm_r_edge;
logic pwm_f_edge;

always_ff @(posedge clk) pwm_ff <= pwm;
assign pwm_r_edge =  pwm & ~pwm_ff;
assign pwm_f_edge = ~pwm &  pwm_ff;

logic [ 7:0] inch_counter;
logic [31:0] period_counter;
logic pulse_start;

always_ff @(posedge clk or negedge reset_n) begin
    if (~reset_n) begin
        pulse_start <= 1'b0;
    end
    else begin
        if (pwm_r_edge) begin
            pulse_start <= 1'b1;
        end
        else begin
            if (pwm_f_edge) begin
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
        if (pulse_start == 1'b1) begin
            if (period_counter == (PULSE_WIDTH_PER_INCH * SYSTEM_CLK_FREQ_IN_MHZ - 1)) begin
                period_counter <= '0;
                inch_counter <= inch_counter + 1;
            end
            else begin
                period_counter <= period_counter + 1;
            end
        end
        else begin
            inch_counter <= '0;
            period_counter <= '0;
        end
    end
end

always_ff @(posedge clk or negedge reset_n) begin
    if (~reset_n) begin
        distance       <= '0;
        distance_valid <= 1'b0;
    end
    else begin
        if (pwm_f_edge) begin
            distance <= inch_counter;
        end

        distance_valid <= pwm_f_edge;
    end
end

endmodule