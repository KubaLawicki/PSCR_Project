`timescale 1 ps / 1 ps

import registers_pkg::*;

module upl (
    input  logic                         clk,
    input  logic                         reset_n,

    output registers_pkg::registers__in_t  hwif_in,
    input  registers_pkg::registers__out_t hwif_out,

    input  logic                         pwm_i,
    output logic                         rx_o,

    output logic [3:0]                   led
);

    // ------------------------------------------
    // -------------- Distance logic -------------
    // ------------------------------------------
    logic [7:0] distance;
    logic       distance_valid;

    logic [7:0] range_min;
    logic [7:0] range_max;

    logic [7:0] span;
    assign span = range_max - range_min;

    logic [7:0] q1_max, q2_max, q3_max, q4_max;
    assign q1_max = range_min + (span >> 2);
    assign q2_max = range_min + (span >> 1);
    assign q3_max = range_min + ((span >> 1) + (span >> 2));
    assign q4_max = range_max;

    // ------------------------------------------
    // -------- PMOD interface instance ----------
    // ------------------------------------------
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

    assign hwif_in.PMOD_DISTANCE.DISTANCE.next = distance;

    // ------------------------------------------
    // -------- Control / register outputs -------
    // ------------------------------------------
    always_ff @(posedge clk or negedge reset_n) begin
        if (!reset_n) begin
            rx_o      <= 1'b0;
            range_min <= 8'd0;
            range_max <= 8'd255;
        end
        else begin
            //rx_o <= hwif_out.PMOD_ENABLE.ENABLE.value;
            rx_o      <= 1'b1; // hardcoded enable
            range_min <= hwif_out.MIN_DISTANCE.MINIMUM.value;
            range_max <= hwif_out.MAX_DISTANCE.MAXIMUM.value;
        end
    end

    // ------------------------------------------
    // ------------- PWM PARAMETERS --------------
    // ------------------------------------------
    localparam int CLK_FREQ_HZ       = 100000000;
    localparam int PWM_FREQ_HZ       = 1000;    // 1 kHz PWM carrier
    localparam int BRIGHT_UPDATE_HZ  = 100;     // co 10 ms zmiana jasności

    localparam int PWM_PERIOD       = CLK_FREQ_HZ / PWM_FREQ_HZ;
    localparam int BRIGHT_PERIOD    = CLK_FREQ_HZ / BRIGHT_UPDATE_HZ;

    // ------------------------------------------
    // -------- PWM + brightness logic -----------
    // ------------------------------------------
    logic [$clog2(PWM_PERIOD)-1:0]    pwm_cnt;
    logic [$clog2(BRIGHT_PERIOD)-1:0] bright_cnt;

    logic [7:0] pwm_duty;     // 0–255
    logic       yellow_pwm;

    logic [7:0] offset_in_quarter;
    logic [7:0] quarter_span;
    logic [15:0] numerator;

    // PWM carrier ~1 kHz
    always_ff @(posedge clk or negedge reset_n) begin
        if (!reset_n)
            pwm_cnt <= 0;
        else if (pwm_cnt == PWM_PERIOD-1)
            pwm_cnt <= 0;
        else
            pwm_cnt <= pwm_cnt + 1;
    end

    assign yellow_pwm = (pwm_cnt < ((pwm_duty * PWM_PERIOD) >> 8));

    // Aktualizacja jasności co 10 ms
    always_ff @(posedge clk or negedge reset_n) begin
        if (!reset_n) begin
            bright_cnt <= 0;
            pwm_duty   <= 8'd0;
        end
        else begin
            if (bright_cnt == BRIGHT_PERIOD-1) begin
                bright_cnt <= 0;

                

                quarter_span = span >> 2;

                if (distance <= q1_max)
                    offset_in_quarter = distance - range_min;
                else if (distance <= q2_max)
                    offset_in_quarter = distance - q1_max;
                else if (distance <= q3_max)
                    offset_in_quarter = distance - q2_max;
                else if (distance <= q4_max)
                    offset_in_quarter = distance - q3_max;
                else
                    offset_in_quarter = 0;

                // Zabezpieczenie przed dzieleniem przez zero
                if (quarter_span > 0) begin
                    // 1. Obliczamy licznik (numerator) na 16 bitach, aby uniknąć overflow.
                    //    (quarter_span - offset) -> odwraca logikę (im dalej, tym mniej)
                    //    * 255 -> skaluje do zakresu PWM
                    
                    numerator = (quarter_span - offset_in_quarter) * 16'd255;

                    // 2. Dzielimy przez szerokość ćwiartki
                    pwm_duty <= numerator / quarter_span;
                end
                else begin
                    // Jeśli ćwiartka ma rozmiar 0, po prostu zgaś lub świeć max (zależy od logiki)
                    pwm_duty <= 8'd0; 
                end
            end
            else begin
                bright_cnt <= bright_cnt + 1;
            end
        end
    end

    // ------------------------------------------
    // -------------- LED control ----------------
    // ------------------------------------------
    logic [3:0] led_next;

    always_ff @(posedge clk or negedge reset_n) begin
        if (!reset_n)
            led <= 4'b0000;
        else
            led <= led_next;
    end

    always_comb begin
        led_next = 4'b0000;

        if (distance < range_min)
            led_next = 4'b1111;

        else if (distance <= q1_max) begin
            led_next = 4'b0111;
            led_next[3] = yellow_pwm;
        end

        else if (distance <= q2_max) begin
            led_next = 4'b0011;
            led_next[2] = yellow_pwm;
        end

        else if (distance <= q3_max) begin
            led_next = 4'b0001;
            led_next[1] = yellow_pwm;
        end

        else if (distance <= q4_max) begin
            led_next = 4'b0000;
            led_next[0] = yellow_pwm;
        end
    end

endmodule
