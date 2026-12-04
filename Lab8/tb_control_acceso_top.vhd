library IEEE;
use IEEE.STD_LOGIC_1164.ALL;

-- Testbench del sistema completo (Hito 5, opcional pero recomendado):
-- KEY/SW cambian en instantes no alineados con el reloj, como en la placa.

entity tb_control_acceso_top is
end entity tb_control_acceso_top;

architecture sim of tb_control_acceso_top is

    constant T_CLK : time := 20 ns;

    signal CLOCK_50 : std_logic := '0';
    signal KEY      : std_logic_vector(1 downto 0) := "10";  -- KEY0 presionado
    signal SW       : std_logic_vector(3 downto 0) := "0000";
    signal LED      : std_logic_vector(7 downto 0);
    signal fin      : boolean := false;

begin

    CLOCK_50 <= not CLOCK_50 after T_CLK/2 when not fin else '0';

    uut : entity work.control_acceso_top
        port map (CLOCK_50 => CLOCK_50, KEY => KEY, SW => SW, LED => LED);

    estimulos : process
        variable errores : integer := 0;

        procedure verificar(esperado : std_logic_vector(2 downto 0); caso : string) is
            variable leds : std_logic_vector(2 downto 0);
        begin
            leds := LED(0) & LED(1) & LED(2);   -- orden LED0 LED1 LED2
            assert leds = esperado
                report "ERROR en '" & caso & "'" severity error;
            if leds /= esperado then
                errores := errores + 1;
            end if;
        end procedure;

        -- Pulsacion de KEY1: presionar ~10 ciclos y soltar
        procedure pulsar_key1 is
        begin
            KEY(1) <= '0'; wait for 10*T_CLK + 7 ns;
            KEY(1) <= '1'; wait for 10*T_CLK + 3 ns;
        end procedure;

    begin
        wait for 6*T_CLK + 5 ns;
        KEY(0) <= '1'; wait for 6*T_CLK;
        verificar("100", "despues del reset: solo LED0");

        SW <= "1010"; wait for 3*T_CLK + 1 ns;
        verificar("100", "SW=1010 sin validar");
        pulsar_key1;
        verificar("010", "validar 1010: solo LED1");

        SW <= "0110"; wait for 5*T_CLK + 9 ns;
        verificar("010", "cambio de SW sin validar (aceptado)");
        pulsar_key1;
        verificar("001", "validar 0110: solo LED2");

        SW <= "1011"; pulsar_key1 ;
        verificar("001", "validar 1011 desde rechazado");
        SW <= "1010"; wait for 5*T_CLK;
        verificar("001", "cambio de SW sin validar (rechazado)");
        pulsar_key1;
        verificar("010", "validar 1010 desde rechazado");
        pulsar_key1;
        verificar("010", "validar 1010 desde aceptado");

        -- KEY1 mantenido 100 ciclos: una sola validacion
        SW <= "0000";
        KEY(1) <= '0'; wait for 100*T_CLK + 4 ns;
        verificar("001", "KEY1 mantenido");
        SW <= "1010"; wait for 20*T_CLK;
        verificar("001", "KEY1 mantenido y SW cambia: no revalida");
        KEY(1) <= '1'; wait for 10*T_CLK;
        verificar("001", "soltar KEY1 no valida");

        -- Reset con prioridad: KEY0 y KEY1 juntos
        -- (mientras KEY0 esta presionado el HDL generado apaga los 3 LED;
        --  se verifica al soltar KEY0, con KEY1 todavia presionado)
        KEY(0) <= '0'; KEY(1) <= '0'; wait for 10*T_CLK + 2 ns;
        KEY(0) <= '1'; wait for 4*T_CLK;
        verificar("100", "KEY0 + KEY1: gana reset");
        wait for 6*T_CLK;
        verificar("100", "soltar KEY0 con KEY1 presionado: no valida");
        KEY(1) <= '1'; wait for 5*T_CLK;
        verificar("100", "estado final espera");

        report "FIN tb_control_acceso_top: errores = " & integer'image(errores) severity note;
        fin <= true;
        wait;
    end process;

end architecture sim;
