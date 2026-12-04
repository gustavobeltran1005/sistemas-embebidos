library IEEE;
use IEEE.STD_LOGIC_1164.ALL;

-- Testbench Hito 1 (b): sistema completo hito1_top.
-- Comprueba con assert que LED0 conmuta UNA vez por pulsacion de KEY1,
-- no cambia mientras se mantiene ni al soltar, y que KEY0 lo reinicia.
-- KEY0/KEY1 son activos en bajo y cambian fuera del flanco del reloj.

entity tb_lab8 is
end entity tb_lab8;

architecture sim of tb_lab8 is

    constant T_CLK : time := 20 ns;

    signal CLOCK_50 : std_logic := '0';
    signal KEY      : std_logic_vector(1 downto 0) := "10";  -- KEY0 presionado (reset)
    signal LED      : std_logic_vector(7 downto 0);
    signal fin      : boolean := false;

begin

    CLOCK_50 <= not CLOCK_50 after T_CLK/2 when not fin else '0';

    uut : entity work.lab8
        port map (CLOCK_50 => CLOCK_50, KEY => KEY, LED => LED);

    estimulos : process
        variable errores : integer := 0;

        procedure verificar(esperado : std_logic; caso : string) is
        begin
            assert LED(0) = esperado
                report "ERROR en '" & caso & "': LED0 = " & std_logic'image(LED(0))
                       & ", esperado = " & std_logic'image(esperado)
                severity error;
            if LED(0) /= esperado then
                errores := errores + 1;
            end if;
        end procedure;

    begin
        -- Reset (KEY0 presionado) y luego se suelta
        wait for 6*T_CLK + 4 ns;
        KEY(0) <= '1';
        wait for 10*T_CLK;
        verificar('0', "despues del reset");

        -- 1) Una pulsacion
        KEY(1) <= '0'; wait for 8*T_CLK + 7 ns;
        verificar('1', "una pulsacion");

        -- 2) Mantenida
        wait for 60*T_CLK + 2 ns;
        verificar('1', "pulsacion mantenida");

        -- 3) Liberacion
        KEY(1) <= '1'; wait for 10*T_CLK + 13 ns;
        verificar('1', "liberacion");

        -- 4) Dos pulsaciones sucesivas -> vuelve a '1' (1 -> 0 -> 1)
        KEY(1) <= '0'; wait for 7*T_CLK + 9 ns;
        verificar('0', "segunda pulsacion");
        KEY(1) <= '1'; wait for 7*T_CLK + 3 ns;
        KEY(1) <= '0'; wait for 7*T_CLK + 15 ns;
        verificar('1', "tercera pulsacion");
        KEY(1) <= '1'; wait for 10*T_CLK + 6 ns;
        verificar('1', "liberacion final");

        -- 5) Reset con KEY0
        KEY(0) <= '0'; wait for 6*T_CLK + 8 ns;
        verificar('0', "reset con KEY0");
        KEY(0) <= '1'; wait for 6*T_CLK;
        verificar('0', "despues de soltar KEY0");

        report "FIN tb_hito1_top: errores = " & integer'image(errores) severity note;
        fin <= true;
        wait;
    end process;

end architecture sim;
