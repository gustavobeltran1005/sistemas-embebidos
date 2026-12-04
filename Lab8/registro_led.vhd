library IEEE;
use IEEE.STD_LOGIC_1164.ALL;

-- Registro de LED0 con conmutacion (flip-flop T).
-- Cada ciclo en que 'conmutar' = '1' invierte la salida.
-- Reset sincrono, activo en alto: LED apagado.

entity registro_led is
    port (
        clk      : in  std_logic;
        rst      : in  std_logic;   -- reset sincrono, activo en alto
        conmutar : in  std_logic;   -- pulso de un ciclo (salida del detector)
        led      : out std_logic
    );
end entity registro_led;

architecture rtl of registro_led is
    signal estado_led : std_logic := '0';
begin

    process(clk)
    begin
        if rising_edge(clk) then
            if rst = '1' then
                estado_led <= '0';
            elsif conmutar = '1' then
                estado_led <= not estado_led;
            end if;
        end if;
    end process;

    led <= estado_led;

end architecture rtl;
