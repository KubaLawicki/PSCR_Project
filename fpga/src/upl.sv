`timescale 1 ps / 1 ps

import registers_pkg::*;

module upl (
    input  logic                     clk,
    input  logic                     reset_n,

    output registers_pkg::registers__in_t  hwif_in,
    input  registers_pkg::registers__out_t hwif_out,

    input  logic                     pwm_i,
    output logic                     rx_o,

    output logic [3:0]               led
);

    // ------------------------------------------
    // -------------- Distance logic -------------
    // ------------------------------------------
    logic [7:0] distance;
    logic       distance_valid;

    // Parameters for LED visualization
    //parameter logic [7:0] range_min = 0;
    //parameter logic [7:0] range_max = 25;
    logic [7:0] range_min;
    logic [7:0] range_max;


    // Full span
    logic [7:0] span;
    assign span = range_max - range_min;

    // Divide range into 4 quarters using bit shifts
    logic [7:0] q1_max, q2_max, q3_max, q4_max;
    assign q1_max = range_min + (span >> 2);                  // 1/4
    assign q2_max = range_min + (span >> 1);                  // 1/2
    assign q3_max = range_min + ((span >> 1) + (span >> 2));  // 3/4
    assign q4_max = range_max;                                // full

    // PMOD interface instance
    pmod_interface #(
        .SYSTEM_CLK_FREQ_IN_MHZ(100),
        .PULSE_WIDTH_PER_INCH(147)
    ) pmod_interface_inst (
        .clk            (clk),
        .reset_n        (reset_n),
        .pwm_i          (pwm_i),
        .distance       (distance),
        .distance_valid (distance_valid)
    );

    // Write distance to registers
    assign hwif_in.PMOD_DISTANCE.DISTANCE.next = distance;

    // Register output LEDs
    always_ff @(posedge clk or negedge reset_n) begin
        if (~reset_n)
            led <= 4'b0000;
        else
            led <= led_next;
    end

    // PMOD enable output
    always_ff @(posedge clk or negedge reset_n) begin
        if (~reset_n) begin
            rx_o <= 1'b0;
            range_min <= 8'd0;
            range_max <= 8'd255;
        end
        else begin
            //rx_o <= hwif_out.PMOD_ENABLE.ENABLE.value;
            rx_o <= 1'b1; //to jest zhardcodowane zeby nie trzeba bylo wlaczac poprzez devmem
            range_min <= hwif_out.MIN_DISTANCE.MINIMUM.value;
            range_max <= hwif_out.MAX_DISTANCE.MAXIMUM.value;
        end
    end

    // ------------------------------------------
    // -------------- LED control ----------------
    // ------------------------------------------
    logic [3:0] led_next;
    logic [31:0] blink_counter;
    logic yellow_state;

    // Blink parameters
    parameter int MAX_BLINK   = 50000000; // 1 Hz wolne miganie
    parameter int MIN_BLINK   = 850000;      // ~60 Hz szybkie miganie 

    logic [31:0] blink_limit;
    logic [7:0]  quarter_span;

    always_ff @(posedge clk or negedge reset_n) begin
        if (~reset_n) begin
            blink_counter <= 0;
            yellow_state <= 0;
        end
        else begin
            // Determine quarter and offset
            logic [7:0] offset_in_quarter;
            quarter_span = span >> 2; // one quarter

            if (distance <= q1_max)
                offset_in_quarter = distance - range_min;
            else if (distance <= q2_max)
                offset_in_quarter = distance - q1_max;
            else if (distance <= q3_max)
                offset_in_quarter = distance - q2_max;
            else if (distance <= q4_max)
                offset_in_quarter = distance - q3_max;
            else
                offset_in_quarter = 0; // above max

            // Calculate progressive blink limit
            //blink_limit = MIN_BLINK + ((quarter_span - offset_in_quarter) * (MAX_BLINK - MIN_BLINK) / quarter_span);
            blink_limit = MIN_BLINK + (offset_in_quarter * (MAX_BLINK - MIN_BLINK) / quarter_span);

            // Increment counter and toggle yellow LED
            blink_counter <= blink_counter + 1;
            if (blink_counter > blink_limit) begin
                yellow_state <= ~yellow_state;
                blink_counter <= 0;
            end
        end
    end

    // LED assignment logic
    always_comb begin
        led_next = 4'b0000;

        // Below minimum: all green
        if (distance < range_min) begin
            led_next = 4'b1111;
        end

        // Q1
        else if (distance <= q1_max) begin
            led_next = 4'b0111;          // 3 green LEDs
            led_next[3] = yellow_state;  // blinking LED
        end

        // Q2
        else if (distance <= q2_max) begin
            led_next = 4'b0011;          // 2 green LEDs
            led_next[2] = yellow_state;  // blinking LED
        end

        // Q3
        else if (distance <= q3_max) begin
            led_next = 4'b0001;          // 1 green LED
            led_next[1] = yellow_state;  // blinking LED
        end

        // Q4
        else if (distance <= q4_max) begin
            led_next = 4'b0000;
            led_next[0] = yellow_state;  // blinking LED
        end

        // Above max: all off
        else begin
            led_next = 4'b0000;
        end
    end


    

endmodule
