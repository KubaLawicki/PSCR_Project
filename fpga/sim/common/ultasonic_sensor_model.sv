`timescale 1 ps / 1 ps

module ultrasonic_sensor_model (
    output logic       pwm_o, // pulse width (PW) input from sensor
    input  logic       rx_i,  // PMOD enable
    input  logic [7:0] distance
);

logic [7:0] distance_tmp;

initial begin
    pwm_o <= 1'b0;

    forever begin
        if (rx_i === 1'b1) begin
            distance_tmp = distance;
            pwm_o <= 1'b1;
            #((distance_tmp * 147us) + 20ns);
            pwm_o <= 1'b0;
            #(49ms - (distance_tmp * 147us) - 20ns);
        end
        else begin
            #1;
            pwm_o <= 1'b0;
        end
    end
end


endmodule