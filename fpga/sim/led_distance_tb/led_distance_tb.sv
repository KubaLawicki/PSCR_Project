//////////////////////////////////////////////////////////////////////////////
//
// LED-vs-Distance Verification Testbench
//
// Drives the ultrasonic sensor model through several distance values and
// checks that the LED outputs match expected quartile patterns and PWM
// duty cycles.
//
// Prerequisites: auto-generated register files must exist at
//   fpga/src/rdl/registers_pkg.sv
//   fpga/src/rdl/registers.sv
//
//////////////////////////////////////////////////////////////////////////////

`timescale 1ns / 1ps

module led_distance_tb;

    import registers_pkg::*;
    import axi4_lite_pkg::*;

    //----------------------------------------------------------------------
    // Parameters
    //----------------------------------------------------------------------
    localparam int TDATA_BYTES      = 4;
    localparam int ADDRESS_WIDTH    = 21;
    localparam int CLK_PERIOD_NS    = 10;        // 100 MHz
    localparam int PWM_PERIOD_CLKS  = 100_000;   // 1 kHz PWM carrier

    //----------------------------------------------------------------------
    // Clock and reset
    //----------------------------------------------------------------------
    logic clk     = 0;
    logic reset_n = 0;

    always #(CLK_PERIOD_NS / 2) clk = ~clk;

    //----------------------------------------------------------------------
    // Sensor model connections
    //----------------------------------------------------------------------
    logic       pwm_wire;
    logic       rx_enable;
    logic [7:0] sensor_distance;

    //----------------------------------------------------------------------
    // LED output
    //----------------------------------------------------------------------
    logic [3:0] led;

    //----------------------------------------------------------------------
    // Register interface
    //----------------------------------------------------------------------
    registers__in_t  hwif_in;
    registers__out_t hwif_out;

    //----------------------------------------------------------------------
    // AXI4-Lite interface
    //----------------------------------------------------------------------
    axi4_lite_if #(
        .DATA_BYTES    (TDATA_BYTES),
        .ADDRESS_WIDTH (ADDRESS_WIDTH)
    ) axi (
        .aclk     (clk),
        .areset_n (reset_n)
    );

    //----------------------------------------------------------------------
    // Register block (auto-generated from RDL)
    //----------------------------------------------------------------------
    registers registers_u (
        .clk             (clk),
        .rst             (~reset_n),
        .s_axil_awready  (axi.awready),
        .s_axil_awvalid  (axi.awvalid),
        .s_axil_awaddr   (axi.awaddr),
        .s_axil_awprot   (axi.awprot),
        .s_axil_wready   (axi.wready),
        .s_axil_wvalid   (axi.wvalid),
        .s_axil_wdata    (axi.wdata),
        .s_axil_wstrb    (axi.wstrb),
        .s_axil_bready   (axi.bready),
        .s_axil_bvalid   (axi.bvalid),
        .s_axil_bresp    (axi.bresp),
        .s_axil_arready  (axi.arready),
        .s_axil_arvalid  (axi.arvalid),
        .s_axil_araddr   (axi.araddr),
        .s_axil_arprot   (axi.arprot),
        .s_axil_rready   (axi.rready),
        .s_axil_rvalid   (axi.rvalid),
        .s_axil_rdata    (axi.rdata),
        .s_axil_rresp    (axi.rresp),
        .hwif_in         (hwif_in),
        .hwif_out        (hwif_out)
    );

    //----------------------------------------------------------------------
    // DUT: ultrasonic processor logic
    //----------------------------------------------------------------------
    upl dut (
        .clk      (clk),
        .reset_n  (reset_n),
        .hwif_in  (hwif_in),
        .hwif_out (hwif_out),
        .pwm_i    (pwm_wire),
        .rx_o     (rx_enable),
        .led      (led)
    );

    //----------------------------------------------------------------------
    // Sensor behavioral model
    //----------------------------------------------------------------------
    ultrasonic_sensor_model sensor (
        .pwm_o    (pwm_wire),
        .rx_i     (rx_enable),
        .distance (sensor_distance)
    );

    //----------------------------------------------------------------------
    // Test bookkeeping
    //----------------------------------------------------------------------
    int tests_run  = 0;
    int tests_pass = 0;
    int tests_fail = 0;

    //----------------------------------------------------------------------
    // AXI4-Lite single-word write
    //----------------------------------------------------------------------
    task automatic axi_write(
        input logic [ADDRESS_WIDTH-1:0] addr,
        input logic [31:0]              data
    );
        logic aw_done, w_done;
        aw_done = 0;
        w_done  = 0;

        @(posedge clk);
        axi.awvalid <= 1;
        axi.awaddr  <= addr;
        axi.awprot  <= '0;
        axi.wvalid  <= 1;
        axi.wdata   <= data;
        axi.wstrb   <= 4'hF;

        // Wait for both address and data handshakes
        while (!aw_done || !w_done) begin
            @(posedge clk);
            if (!aw_done && axi.awready) begin
                aw_done = 1;
                axi.awvalid <= 0;
            end
            if (!w_done && axi.wready) begin
                w_done = 1;
                axi.wvalid <= 0;
            end
        end

        // Accept write response
        axi.bready <= 1;
        @(posedge clk);
        while (!axi.bvalid) @(posedge clk);
        axi.bready <= 0;
        @(posedge clk);
    endtask

    //----------------------------------------------------------------------
    // Wait long enough for the sensor model to complete one full cycle
    // (49 ms) and the brightness FSM to update (10 ms), plus margin.
    //----------------------------------------------------------------------
    task automatic wait_for_led_update();
        #(70_000_000);  // 70 ms
    endtask

    //----------------------------------------------------------------------
    // Measure PWM duty-cycle percentage on a specific LED bit over one
    // full PWM carrier period (1 ms = 100 000 clock cycles).
    //----------------------------------------------------------------------
    task automatic measure_duty(
        input  int led_bit,
        output int duty_pct
    );
        int high_count;
        high_count = 0;
        repeat (PWM_PERIOD_CLKS) begin
            @(posedge clk);
            if (led[led_bit]) high_count++;
        end
        duty_pct = (high_count * 100) / PWM_PERIOD_CLKS;
    endtask

    //----------------------------------------------------------------------
    // Check static (non-PWM) LED bits against an expected pattern.
    // mask[i]=1 means bit i is checked; mask[i]=0 means bit i is skipped
    // (it carries PWM and will be verified separately).
    //----------------------------------------------------------------------
    task automatic check_led_static(
        input string      name,
        input logic [3:0]  expected,
        input logic [3:0]  mask
    );
        logic [3:0] got;
        got = led & mask;
        tests_run++;
        if (got === (expected & mask)) begin
            tests_pass++;
            $display("[PASS] %s : led=%04b  expected=%04b  mask=%04b",
                     name, led, expected, mask);
        end else begin
            tests_fail++;
            $display("[FAIL] %s : led=%04b  expected=%04b  mask=%04b",
                     name, led, expected, mask);
        end
    endtask

    //----------------------------------------------------------------------
    // Check that a PWM'd LED bit has a duty-cycle within [min_pct, max_pct].
    //----------------------------------------------------------------------
    task automatic check_duty_range(
        input string name,
        input int    led_bit,
        input int    min_pct,
        input int    max_pct
    );
        int duty;
        measure_duty(led_bit, duty);
        tests_run++;
        if (duty >= min_pct && duty <= max_pct) begin
            tests_pass++;
            $display("[PASS] %s : led[%0d] duty=%0d%%  (expected %0d-%0d%%)",
                     name, led_bit, duty, min_pct, max_pct);
        end else begin
            tests_fail++;
            $display("[FAIL] %s : led[%0d] duty=%0d%%  (expected %0d-%0d%%)",
                     name, led_bit, duty, min_pct, max_pct);
        end
    endtask

    //----------------------------------------------------------------------
    // Main stimulus
    //----------------------------------------------------------------------
    // Configured range: min=20, max=100
    //   span          = 80
    //   quarter_span  = 20
    //   q1_max = 40   q2_max = 60   q3_max = 80   q4_max = 100
    //
    // LED mapping (from upl.sv):
    //   distance < min        -> 4'b1111  (all on)
    //   distance <= q1_max    -> led[2:0]=111, led[3]=PWM
    //   distance <= q2_max    -> led[1:0]=11,  led[2]=PWM
    //   distance <= q3_max    -> led[0]=1,     led[1]=PWM
    //   distance <= q4_max    -> led[0]=PWM
    //   distance >  q4_max    -> 4'b0000  (all off)
    //
    // PWM duty for mid-quarter (offset = 10 out of 20):
    //   pwm_duty = (20-10)*255/20 = 127  ->  ~50 %
    //----------------------------------------------------------------------
    initial begin
        // Idle AXI master signals
        axi.awvalid = 0; axi.awaddr = '0; axi.awprot = '0;
        axi.wvalid  = 0; axi.wdata  = '0; axi.wstrb  = '0;
        axi.bready  = 0;
        axi.arvalid = 0; axi.araddr = '0; axi.arprot = '0;
        axi.rready  = 0;

        sensor_distance = 8'd0;

        // Reset
        $display("\n=== LED-vs-Distance Verification ===\n");
        $display("Applying reset ...");
        reset_n = 0;
        #200;
        reset_n = 1;
        repeat (10) @(posedge clk);

        // Program range registers
        $display("Writing MIN_DISTANCE=20, MAX_DISTANCE=100 via AXI ...\n");
        axi_write(21'h14, 32'd20);   // MIN_DISTANCE @ 0x14
        axi_write(21'h10, 32'd100);  // MAX_DISTANCE @ 0x10
        repeat (5) @(posedge clk);

        // ==============================================================
        // Test 1 — distance below minimum  →  all LEDs ON
        // ==============================================================
        $display("--- Test 1 : distance=10  (below min=20) ---");
        sensor_distance = 8'd10;
        wait_for_led_update();
        check_led_static("below_min", 4'b1111, 4'b1111);

        // ==============================================================
        // Test 2 — Q1 mid-point (distance=30)
        //   led[2:0]=111  led[3]=PWM ~50 %
        // ==============================================================
        $display("\n--- Test 2 : distance=30  (Q1, mid-quarter) ---");
        sensor_distance = 8'd30;
        wait_for_led_update();
        check_led_static("Q1 static", 4'b0111, 4'b0111);
        check_duty_range("Q1 led[3]", 3, 40, 60);

        // ==============================================================
        // Test 3 — Q2 mid-point (distance=50)
        //   led[1:0]=11  led[3]=0  led[2]=PWM ~50 %
        // ==============================================================
        $display("\n--- Test 3 : distance=50  (Q2, mid-quarter) ---");
        sensor_distance = 8'd50;
        wait_for_led_update();
        check_led_static("Q2 static", 4'b0011, 4'b1011);
        check_duty_range("Q2 led[2]", 2, 40, 60);

        // ==============================================================
        // Test 4 — Q3 mid-point (distance=70)
        //   led[0]=1  led[3:2]=00  led[1]=PWM ~50 %
        // ==============================================================
        $display("\n--- Test 4 : distance=70  (Q3, mid-quarter) ---");
        sensor_distance = 8'd70;
        wait_for_led_update();
        check_led_static("Q3 static", 4'b0001, 4'b1101);
        check_duty_range("Q3 led[1]", 1, 40, 60);

        // ==============================================================
        // Test 5 — Q4 mid-point (distance=90)
        //   led[3:1]=000  led[0]=PWM ~50 %
        // ==============================================================
        $display("\n--- Test 5 : distance=90  (Q4, mid-quarter) ---");
        sensor_distance = 8'd90;
        wait_for_led_update();
        check_led_static("Q4 static", 4'b0000, 4'b1110);
        check_duty_range("Q4 led[0]", 0, 40, 60);

        // ==============================================================
        // Test 6 — distance above maximum  →  all LEDs OFF
        // ==============================================================
        $display("\n--- Test 6 : distance=110  (above max=100) ---");
        sensor_distance = 8'd110;
        wait_for_led_update();
        check_led_static("above_max", 4'b0000, 4'b1111);

        // ==============================================================
        // Summary
        // ==============================================================
        $display("\n=== RESULTS: %0d/%0d passed, %0d failed ===",
                 tests_pass, tests_run, tests_fail);
        if (tests_fail == 0)
            $display("ALL TESTS PASSED\n");
        else
            $display("SOME TESTS FAILED\n");

        $finish;
    end

    //----------------------------------------------------------------------
    // Timeout watchdog (500 ms of simulated time)
    //----------------------------------------------------------------------
    initial begin
        #(500_000_000);
        $display("\n[ERROR] Simulation timed out!");
        $finish;
    end

endmodule
