#pragma once

/*
StarChaser state export (Starpilot only). Added by the starchaser-procgen fork; game logic is untouched.

Info arrays (all per env, written in StarPilotGame::observe()):
  sc_player   float32 [8]           x, y, vx, vy, rx, ry, health, alive
  sc_entities float32 [MAX_E, 10]   type, x, y, vx, vy, rx, ry, health, occluded, valid
  sc_counts   int32   [N_TYPES]     number of live entities of each type id 0..N_TYPES-1 (uncapped)
  sc_meta     float32 [4]           cur_time, scroll_offset, n_exported_candidates (before the MAX_E cap), cloud_cover
  sc_event    float32 [4]           about the step that just ENDED (gym3 resets before observing on done):
                                    death_type (-1 none), level_complete, episode_len_at_end, done

Coordinates are world units, which are screen units in Starpilot (fixed 16x16 box, x right, y up).
vx, vy are displacement per step (for the ship: the displacement it actually made this step, after edge clipping).
Entities are exported in priority order (enemy bolts, enemies/turrets, meteors, clouds, finish line, player shots),
each group in entity-vector order, so truncation at MAX_E drops player shots first. Explosions are not exported.
occluded = 1 if >= 80% of the entity's box is covered by a single cloud's box (clouds are drawn on top;
           their sprites are rounded, so box overlap overstates coverage).
*/

const int SC_MAX_E = 64;
const int SC_E_FIELDS = 10;
const int SC_N_TYPES = 10;
const int SC_PLAYER_FIELDS = 8;
const int SC_META_FIELDS = 4;
const int SC_EVENT_FIELDS = 4;
