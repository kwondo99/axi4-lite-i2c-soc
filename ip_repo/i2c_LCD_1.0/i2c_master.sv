module i2c_lcd_top (
    input  logic       clk,
    input  logic       resetn,
    input  logic       cmd_start,
    input  logic [7:0] lcd_data,
    input  logic       rs,
    output logic       busy,
    output logic       done,
    output logic       scl,
    inout  logic       sda
);
    logic sda_o, sda_i;

    assign sda   = sda_o ? 1'bz : 1'b0;
    assign sda_i = sda;

    i2c_lcd U_I2C_LCD (
        .clk      (clk),
        .resetn   (resetn),
        .cmd_start(cmd_start),
        .lcd_data (lcd_data),
        .rs       (rs),
        .busy     (busy),
        .done     (done),
        .scl      (scl),
        .sda_o    (sda_o),
        .sda_i    (sda_i)
    );
endmodule

module i2c_lcd (
    input  logic       clk,
    input  logic       resetn,
    input  logic       cmd_start,
    input  logic [7:0] lcd_data,
    input  logic       rs,
    output logic       busy,
    output logic       done,
    output logic       scl,
    output logic       sda_o,
    input  logic       sda_i
);
    // PCF8574 addr: 0x27, Write -> (0x27<<1) = 0x4E
    localparam logic [7:0] ADDR_W = 8'h4E;

    // PCF8574 핀 매핑: {D7,D6,D5,D4, BL, E, RW, RS}
    //  BL(백라이트) = 항상 1, RW = 0(쓰기)

    typedef enum logic [2:0] {
        IDLE,
        START,
        LOAD,       
        DATA,
        DATA_ACK,
        STOP
    } state_e;

    state_e            state;

    logic       [7:0]  div_cnt;
    logic              qtr_tick;
    logic              scl_r;
    logic              sda_r;
    logic       [1:0]  step;
    logic       [7:0]  tx_shift_reg;
    logic       [2:0]  bit_cnt;
    logic       [2:0]  byte_idx;    
    logic              ack_err;

    logic [3:0] hi_nib, lo_nib;
    logic [7:0] nib_b1, nib_b2, nib_b3, nib_b4;

    assign hi_nib = lcd_data[7:4];
    assign lo_nib = lcd_data[3:0];

    // {nibble, BL=1, E, RW=0, RS}
    assign nib_b1 = {hi_nib, 1'b1, 1'b1, 1'b0, rs}; 
    assign nib_b2 = {hi_nib, 1'b1, 1'b0, 1'b0, rs}; 
    assign nib_b3 = {lo_nib, 1'b1, 1'b1, 1'b0, rs}; 
    assign nib_b4 = {lo_nib, 1'b1, 1'b0, 1'b0, rs}; 

    assign scl  = scl_r;
    assign sda_o = sda_r;
    assign busy = (state != IDLE);

    // 1/4 SCL period tick
    always_ff @(posedge clk) begin
        if (!resetn) begin
            div_cnt  <= 0;
            qtr_tick <= 1'b0;
        end else begin
            if (div_cnt == 250 - 1) begin
                div_cnt  <= 0;
                qtr_tick <= 1'b1;
            end else begin
                div_cnt  <= div_cnt + 1;
                qtr_tick <= 1'b0;
            end
        end
    end

    always_ff @(posedge clk) begin
        if (!resetn) begin
            state        <= IDLE;
            scl_r        <= 1'b1;
            sda_r        <= 1'b1;
            step         <= 0;
            done         <= 1'b0;
            tx_shift_reg <= 0;
            bit_cnt      <= 0;
            byte_idx     <= 0;
            ack_err      <= 1'b0;
        end else begin
            done <= 1'b0;

            case (state)
                IDLE: begin
                    scl_r <= 1'b1;
                    sda_r <= 1'b1;
                    if (cmd_start) begin
                        state    <= START;
                        step     <= 0;
                        byte_idx <= 0;
                        ack_err  <= 1'b0;
                    end
                end

                START: begin
                    if (qtr_tick) begin
                        case (step)
                            2'd0: begin sda_r <= 1'b1; scl_r <= 1'b1; step <= 2'd1; end
                            2'd1: begin sda_r <= 1'b0; scl_r <= 1'b1; step <= 2'd2; end
                            2'd2: begin sda_r <= 1'b0; scl_r <= 1'b0; step <= 2'd3; end
                            2'd3: begin
                                sda_r <= 1'b0;
                                scl_r <= 1'b0;
                                step  <= 2'd0;
                                state <= LOAD;
                            end
                        endcase
                    end
                end

                LOAD: begin
                    case (byte_idx)
                        3'd0:    tx_shift_reg <= ADDR_W;
                        3'd1:    tx_shift_reg <= nib_b1;
                        3'd2:    tx_shift_reg <= nib_b2;
                        3'd3:    tx_shift_reg <= nib_b3;
                        3'd4:    tx_shift_reg <= nib_b4;
                        default: tx_shift_reg <= 8'h00;
                    endcase
                    bit_cnt <= 0;
                    step    <= 0;
                    state   <= DATA;
                end

                DATA: begin
                    if (qtr_tick) begin
                        case (step)
                            2'd0: begin step <= 2'd1; scl_r <= 1'b0; sda_r <= tx_shift_reg[7]; end
                            2'd1: begin step <= 2'd2; scl_r <= 1'b1; end
                            2'd2: begin step <= 2'd3; scl_r <= 1'b1; end
                            2'd3: begin
                                step  <= 2'd0;
                                scl_r <= 1'b0;
                                tx_shift_reg <= {tx_shift_reg[6:0], 1'b0};
                                if (bit_cnt == 7) begin
                                    state <= DATA_ACK;
                                end else begin
                                    bit_cnt <= bit_cnt + 1;
                                end
                            end
                        endcase
                    end
                end

                DATA_ACK: begin
                    if (qtr_tick) begin
                        case (step)
                            2'd0: begin step <= 2'd1; scl_r <= 1'b0; sda_r <= 1'b1; end
                            2'd1: begin step <= 2'd2; scl_r <= 1'b1; end
                            2'd2: begin step <= 2'd3; scl_r <= 1'b1;
                                       if (sda_i) ack_err <= 1'b1; end          
                            2'd3: begin
                                step  <= 2'd0;
                                scl_r <= 1'b0;
                                if (byte_idx == 3'd4) begin
                                    state <= STOP;        
                                end else begin
                                    byte_idx <= byte_idx + 1;
                                    state    <= LOAD;     // next byte 
                                end
                            end
                        endcase
                    end
                end

                STOP: begin
                    if (qtr_tick) begin
                        case (step)
                            2'd0: begin sda_r <= 1'b0; scl_r <= 1'b0; step <= 2'd1; end
                            2'd1: begin sda_r <= 1'b0; scl_r <= 1'b1; step <= 2'd2; end
                            2'd2: begin sda_r <= 1'b1; scl_r <= 1'b1; step <= 2'd3; end
                            2'd3: begin
                                sda_r <= 1'b1;
                                scl_r <= 1'b1;
                                step  <= 2'd0;
                                done  <= 1'b1;  // 1 tick
                                state <= IDLE;
                            end
                        endcase
                    end
                end

                default: state <= IDLE;
            endcase
        end
    end
endmodule