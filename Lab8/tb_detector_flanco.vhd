library IEEE;
use IEEE.STD_LOGIC_1164.ALL;

-- Testbench Hito 1 (a): sincronizador_2ff + detector_flanco.
-- KEY1 (activo en bajo) se invierte, se sincroniza y entra al detector.
-- Se comprueba con assert que cada pulsacion produce UN pulso de UN ciclo,
-- que mantenerla no genera mas pulsos y que soltarla no genera pulsos.
-- KEY1 cambia en instantes NO alineados con el flanco del reloj.

entity tb_detector_flanco is
end entity tb_detector_flanco;

architecture sim of tb_detector_flanco is

    constant T_CLK : time := 20 ns;  -- 50 MHz

    signal clk        : std_logic := '0';
    signal rst        : std_logic := '1';
    signal key1       : std_logic := '1';   -- suelto
    signal key1_n     : std_logic;
    signal key1_sync  : std_logic;
    signal pulso      : std_logic;
    signal fin        : boolean := false;

    signal cant_pulsos : integer := 0;      -- pulsos contados por el monitor
    signal errores_mon : integer := 0;      -- errores del monitor de ancho

begin

    clk <= not clk after T_CLK/2 when not fin else '0';

    key1_n <= not key1;

    u_sync : entity work.sincronizador_2ff
        port map (clk => clk, entrada_async => key1_n, salida_sync => key1_sync);

    uut : entity work.detector_flanco
        port map (clk => clk, rst => rst, entrada => key1_sync, pulso => pulso);

    -- Monitor: cuenta pulsos y verifica que ninguno dure mas de un ciclo
    monitor : process(clk)
        variable pulso_ant : std_logic := '0';
    begin
        if rising_edge(clk) then
            if pulso = '1' then
                if pulso_ant = '1' then
                    report "ERROR: el pulso dura mas de un ciclo" severity error;
                    errores_mon <= errores_mon + 1;
                else
                    cant_pulsos <= cant_pulsos + 1;
                end if;
            end if;
            pulso_ant := pulso;
        end if;
    end process;

    estimulos : process
        variable errores : integer := 0;

        procedure verificar(esperado : integer; caso : string) is
        begin
            assert cant_pulsos = esperado
                report "ERROR en '" & caso & "': pulsos = " & integer'image(cant_pulsos)
                       & ", esperado = " & integer'image(esperado)
                severity error;
            if cant_pulsos /= esperado then
                errores := errores + 1;
            end if;
        end procedure;

    begin
        -- Reset durante 5 ciclos
        wait for 5*T_CLK + 3 ns;
        rst <= '0';
        wait for 10*T_CLK;
        verificar(0, "arranque sin pulsar (sin pulso espurio)");

        -- 1) Una pulsacion (KEY1 baja a mitad de ciclo, +7 ns)
        key1 <= '0';
        wait for 8*T_CLK + 7 ns;
        verificar(1, "una pulsacion");

        -- 2) Pulsacion mantenida: 50 ciclos mas presionado
        wait for 50*T_CLK + 3 ns;
        verificar(1, "pulsacion mantenida");

        -- 3) Liberacion: soltar no debe generar pulso
        key1 <= '1';
        wait for 10*T_CLK + 11 ns;
        verificar(1, "liberacion");

        -- 4) Dos pulsaciones sucesivas (instantes no alineados)
        key1 <= '0'; wait for 6*T_CLK + 13 ns;
        key1 <= '1'; wait for 6*T_CLK + 4 ns;
        key1 <= '0'; wait for 6*T_CLK + 9 ns;
        key1 <= '1'; wait for 8*T_CLK + 1 ns;
        verificar(3, "dos pulsaciones sucesivas");

        -- 5) Pulsacion presionada durante el reset: no debe contar
        rst  <= '1';
        key1 <= '0'; wait for 8*T_CLK + 5 ns;
        rst  <= '0'; wait for 8*T_CLK;
        key1 <= '1'; wait for 8*T_CLK;
        verificar(3, "pulsacion durante reset");

        errores := errores + errores_mon;
        report "FIN tb_detector_flanco: pulsos contados = " & integer'image(cant_pulsos)
               & ", errores = " & integer'image(errores)
            severity note;
        fin <= true;
        wait;
    end process;

end architecture sim;
