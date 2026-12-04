library IEEE;
use IEEE.STD_LOGIC_1164.ALL;


entity detector_flanco is
    port (
        clk     : in  std_logic;
        rst     : in  std_logic;   -- reset sincrono, activo en alto
        entrada : in  std_logic;   -- senal sincronizada, activa en alto
        pulso   : out std_logic    -- pulso de un ciclo por flanco ascendente
    );
end entity detector_flanco;

architecture rtl of detector_flanco is
    signal entrada_ant : std_logic := '1';  -- valor de 'entrada' en el ciclo anterior
    signal pulso_reg   : std_logic := '0';
begin

    process(clk)
    begin
        if rising_edge(clk) then
            if rst = '1' then
                entrada_ant <= '1';   -- "como si ya estuviera en alto"
                pulso_reg   <= '0';
            else
                entrada_ant <= entrada;
                -- flanco ascendente: ahora '1' y antes '0'
               -- pulso_reg   <= entrada and (not entrada_ant);
            end if;
        end if;
    end process;

    pulso <= entrada and (not entrada_ant);--pulso_reg;

end architecture rtl;
