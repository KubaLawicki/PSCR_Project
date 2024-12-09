// --------------------------------------------------------
// ------------ User Programable Logic Module -------------
// --------------------------------------------------------

`timescale 1 ps / 1 ps

import registers_pkg::*;

module upl (
    input                logic            clk,
    input                logic            reset_n,

    output registers_pkg::registers__in_t hwif_in,
    input registers_pkg::registers__out_t hwif_out,

    input                logic            pwm_i, // pulse width (PW) input from sensor
    output               logic            rx_o,  // PMOD enable

    output               logic    [  3:0] led
);

logic [7:0] distance; // distance output (cm) - to be written in registers 
logic       distance_valid;

pmod_interface #(
    .SYSTEM_CLK_FREQ_IN_MHZ     (100), // system clock frequency, in MHz
    .PULSE_WIDTH_PER_INCH       (147)  // pulse width per inch, in microseconds
) pmod_interface_inst (
    .clk            (clk),           // system clock 100 MHz
    .reset_n        (reset_n),       // asynchronous negative reset
    .pwm_i          (pwm_i),         // pulse width (PW) input from sensor
    .distance       (distance),      // distance output (inch)
    .distance_valid (distance_valid) // distance data valid
);

// ------------------------------------------
// ----------------- HW IN ------------------
// ------------------------------------------
assign hwif_in.PMOD_DISTANCE.DISTANCE.next = distance;

// ------------------------------------------
// ----------------- HW OUT -----------------
// ------------------------------------------
always_ff @(posedge clk or negedge reset_n) begin
    if (~reset_n) begin
        led <= '0;
    end
    else begin
        led <= hwif_out.LEDS.LED.value;
    end
end

always_ff @(posedge clk or negedge reset_n) begin
    if (~reset_n) begin
        rx_o <= 1'b0;
    end
    else begin
        rx_o <= hwif_out.PMOD_ENABLE.ENABLE.value;
    end
end

endmodule