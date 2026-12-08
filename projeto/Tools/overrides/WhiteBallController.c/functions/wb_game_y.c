static int32_t wb_game_y(GlobalWork *gw, int32_t py) { return gw ? (int32_t)(py * gw->fScreenScale) - gw->iScreenOffsetY : py; }
