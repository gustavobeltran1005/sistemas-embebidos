library IEEE;
use IEEE.STD_LOGIC_1164.ALL;

-- =====================================================================
-- Testbench Hito 4: FSM fsm_acceso (sin pulsadores ni sincronizadores).
-- Los estimulos cambian lejos del flanco (2 ns despues del flanco
-- ascendente) y las salidas se verifican 2 ns despues de cada flanco.
--
-- RESET: el HDL que genera el State Machine Editor pone las tres
-- salidas en '0' MIENTRAS reset = '1' (las calcula en el mismo proceso
-- que el proximo estado). Por eso la indicacion de ESPERA se verifica
-- apenas se suelta el reset, antes del siguiente flanco: ahi se ve el
-- estado al que llevo el reset.
--
-- ERROR DELIBERADO: poner FORZAR_ERROR := true, simular, ver el
-- mensaje de error en Transcript (y errores = 1 en el report final),
-- y volver a dejarlo en false.
-- =====================================================================

entity tb_fsm_acceso is
end entity tb_fsm_acceso;

architecture sim of tb_fsm_acceso is

    constant T_CLK        : time    := 20 ns;
    constant FORZAR_ERROR : boolean := false;   -- true = comprobacion incorrecta a proposito

    signal clock         : std_logic := '0';
    signal reset         : std_logic := '1';
    signal validar       : std_logic := '0';
    signal codigo_ok     : std_logic := '0';
    signal led_espera    : std_logic;
    signal led_aceptado  : std_logic;
    signal led_rechazado : std_logic;
    signal fin           : boolean := false;

    -- Salidas esperadas (LED0 LED1 LED2)
    constant ESPERA    : std_logic_vector(2 downto 0) := "100";
    constant ACEPTADO  : std_logic_vector(2 downto 0) := "010";
    constant RECHAZADO : std_logic_vector(2 downto 0) := "001";

    function nombre(v : std_logic_vector(2 downto 0)) return string is
    begin
        if    v = "100" then return "ESPERA (100)";
        elsif v = "010" then return "ACEPTADO (010)";
        elsif v = "001" then return "RECHAZADO (001)";
        elsif v = "000" then return "000";
        elsif v = "110" then return "110";
        elsif v = "101" then return "101";
        elsif v = "011" then return "011";
        elsif v = "111" then return "111";
        else                 return "valor con U/X";
        end if;
    end function;

begin

    clock <= not clock after T_CLK/2 when not fin else '0';

    uut : entity work.fsm_acceso
        port map (
            clock         => clock,
            reset         => reset,
            validar       => validar,
            codigo_ok     => codigo_ok,
            led_espera    => led_espera,
            led_aceptado  => led_aceptado,
            led_rechazado => led_rechazado
        );

    estimulos : process
        variable errores : integer := 0;
        variable casos   : integer := 0;
        variable salidas : std_logic_vector(2 downto 0);

        -- Espera un flanco ascendente y deja 2 ns para que se actualicen las salidas
        procedure ciclo is
        begin
            wait until rising_edge(clock);
            wait for 2 ns;
        end procedure;

        procedure ciclos(n : integer) is
        begin
            for i in 1 to n loop
                ciclo;
            end loop;
        end procedure;

        procedure verificar(esperado : std_logic_vector(2 downto 0); caso : string) is
        begin
            salidas := led_espera & led_aceptado & led_rechazado;
            casos   := casos + 1;
            assert salidas = esperado
                report "ERROR en '" & caso & "': LEDs = " & nombre(salidas)
                       & ", esperado = " & nombre(esperado)
                severity error;
            if salidas /= esperado then
                errores := errores + 1;
            end if;
        end procedure;

        -- Aplica 'validar' durante un ciclo con el codigo indicado
        procedure validar_codigo(ok : std_logic) is
        begin
            codigo_ok <= ok;
            validar   <= '1';
            ciclo;
            validar   <= '0';
        end procedure;

        -- Suelta el reset y deja 1 ns (sin flanco) para ver las salidas
        procedure soltar_reset is
        begin
            reset <= '0';
            wait for 1 ns;
        end procedure;

        -- Aplica 'reset' durante un ciclo y lo suelta
        procedure aplicar_reset is
        begin
            reset <= '1';
            ciclo;
            soltar_reset;
        end procedure;

    begin
        -- ---------- Reset inicial ----------
        ciclos(3);
        soltar_reset;
        verificar(ESPERA, "reset inicial");
        ciclos(3);
        verificar(ESPERA, "ESPERA: permanece sin validar");

        -- ---------- Cambios de codigo sin validar en ESPERA ----------
        codigo_ok <= '1'; ciclos(3);
        codigo_ok <= '0'; ciclos(3);
        verificar(ESPERA, "ESPERA: cambio de codigo sin validar");

        -- ---------- Validacion correcta desde ESPERA ----------
        validar_codigo('1');
        verificar(ACEPTADO, "ESPERA + codigo correcto");
        ciclos(3);
        verificar(ACEPTADO, "ACEPTADO: permanece sin validar");

        -- ---------- Cambio de codigo sin validar en ACEPTADO ----------
        codigo_ok <= '0'; ciclos(4);
        verificar(ACEPTADO, "ACEPTADO: cambio de codigo sin validar");

        -- ---------- Nueva validacion desde ACEPTADO ----------
        validar_codigo('1');
        verificar(ACEPTADO, "ACEPTADO + codigo correcto");
        validar_codigo('0');
        verificar(RECHAZADO, "ACEPTADO + codigo incorrecto");

        -- ---------- Cambio de codigo sin validar en RECHAZADO ----------
        codigo_ok <= '1'; ciclos(4);
        verificar(RECHAZADO, "RECHAZADO: cambio de codigo sin validar");

        -- ---------- Nueva validacion desde RECHAZADO ----------
        validar_codigo('0');
        verificar(RECHAZADO, "RECHAZADO + codigo incorrecto");
        validar_codigo('1');
        verificar(ACEPTADO, "RECHAZADO + codigo correcto");

        -- ---------- Reset desde cada estado ----------
        aplicar_reset;                                  -- desde ACEPTADO
        verificar(ESPERA, "reset desde ACEPTADO");
        validar_codigo('0');                            -- ESPERA + incorrecto
        verificar(RECHAZADO, "ESPERA + codigo incorrecto");
        aplicar_reset;                                  -- desde RECHAZADO
        verificar(ESPERA, "reset desde RECHAZADO");
        aplicar_reset;                                  -- desde ESPERA
        verificar(ESPERA, "reset desde ESPERA");

        -- ---------- Prioridad del reset sobre validar ----------
        codigo_ok <= '1'; validar <= '1'; reset <= '1';
        ciclo; soltar_reset;
        verificar(ESPERA, "reset + validar(ok) en ESPERA");
        ciclo;                                          -- validar sigue en 1
        verificar(ACEPTADO, "tras soltar reset con validar(ok)");
        reset <= '1'; codigo_ok <= '0';                 -- desde ACEPTADO
        ciclo; soltar_reset;
        verificar(ESPERA, "reset + validar(no ok) desde ACEPTADO");
        ciclo;
        verificar(RECHAZADO, "tras soltar reset con validar(no ok)");
        reset <= '1'; codigo_ok <= '1';                 -- desde RECHAZADO
        ciclo; soltar_reset;
        verificar(ESPERA, "reset + validar(ok) desde RECHAZADO");
        reset <= '1';                                   -- reset mantenido 4 ciclos con validar
        ciclos(4); soltar_reset;
        verificar(ESPERA, "reset mantenido varios ciclos");
        validar <= '0'; codigo_ok <= '0';
        ciclo;
        verificar(ESPERA, "liberacion de reset");

        -- ---------- Validacion mantenida varios ciclos ----------
        -- validar es nivel: cada ciclo con validar='1' se reevalua el codigo
        codigo_ok <= '1'; validar <= '1';
        ciclo;
        verificar(ACEPTADO, "validar mantenido (ok), ciclo 1");
        ciclos(4);
        verificar(ACEPTADO, "validar mantenido (ok), ciclo 5");
        codigo_ok <= '0'; ciclo;
        verificar(RECHAZADO, "validar mantenido, codigo pasa a incorrecto");
        ciclos(3);
        verificar(RECHAZADO, "validar mantenido (no ok)");
        codigo_ok <= '1'; ciclo;
        verificar(ACEPTADO, "validar mantenido, codigo pasa a correcto");
        validar <= '0'; codigo_ok <= '0'; ciclos(3);
        verificar(ACEPTADO, "fin de validar mantenido: conserva");

        -- ---------- Comprobacion deliberadamente incorrecta ----------
        if FORZAR_ERROR then
            verificar(RECHAZADO, "ERROR DELIBERADO (esperado mal a proposito)");
        end if;

        report "FIN tb_fsm_acceso: casos = " & integer'image(casos)
               & ", errores = " & integer'image(errores)
            severity note;
        fin <= true;
        wait;
    end process;

end architecture sim;
