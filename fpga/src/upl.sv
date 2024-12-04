// --------------------------------------------------------
// ------------ User Programable Logic Module -------------
// --------------------------------------------------------

import registers_pkg::*;

module upl (
    input                logic            clk,
    input                logic            reset_n,

    input registers_pkg::registers__in_t  hwif_in,
    input registers_pkg::registers__out_t hwif_out,

    output               logic    [  3:0] led
);

// ------------------------------------------
// ----------------- HW IN ------------------
// ------------------------------------------
logic [31:0] heart_beat_cntr;

always_ff @(posedge clk or negedge reset_n) begin
    if (~reset_n) begin
        heart_beat_cntr <= '0;
    end
    else begin
        heart_beat_cntr <= heart_beat_cntr + 32'h1;
    end
end

`ifdef SIMULATION
    assign hwif_in.HEART_BEAT.COUNTER.next = heart_beat_cntr[ 7: 0];
`else
    assign hwif_in.HEART_BEAT.COUNTER.next = heart_beat_cntr[31:24];
`endif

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


`ifdef LED_DEBUG

    (* keep = "true" *) (* s = "true" *) (* mark_debug = "true" *) logic [ 3:0] DEBUG_led;
    (* keep = "true" *) (* s = "true" *) (* mark_debug = "true" *) logic [31:0] DEBUG_heart_beat_cntr;

    always @ (posedge clk)
    begin
        DEBUG_led <= led;
        DEBUG_heart_beat_cntr <= heart_beat_cntr;
    end
`endif


endmodule