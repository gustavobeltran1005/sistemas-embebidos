-- =============================================================
-- Laboratorio 7 - Hito 1
-- Entidad: medio_sumador
-- Descripcion: medio sumador de 1 bit con asignaciones concurrentes
--   S = A xor B   suma
--   C = A and B   acarreo
-- =============================================================
library ieee;
use ieee.std_logic_1164.all;

entity lab7hito1 is
    port (
        A : in  std_logic;
        B : in  std_logic;
        S : out std_logic;
        C : out std_logic
    );
end lab7hito1;

architecture flujo of lab7hito1 is
begin
    -- Asignaciones concurrentes, se reevaluan cada vez que cambia A o B
    S <= A xor B;
    C <= A and B;
end flujo;
