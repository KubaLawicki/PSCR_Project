`timescale 1 ps / 1 ps

module ultrasonic_sensor_model (
    output logic       pw_o, // pulse width (PW) input from sensor
    input  logic       rx_i, // PMOD enable
    input  logic [7:0] distance
);

logic [7:0] distance_tmp;

initial begin
    pw_o <= 1'b0;

    forever begin
        if (rx_i === 1'b1) begin
            distance_tmp = distance;
            pw_o <= 1'b1;
            #(distance_tmp * 147ns);
            pw_o <= 1'b0;
            #(49000ns - distance_tmp * 147ns);
        end
        else begin
            #1;
            pw_o <= 1'b0;
        end
    end
end


endmodule