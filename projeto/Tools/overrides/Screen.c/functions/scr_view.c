static View *scr_view(void *u, int pos, View *convert) { (void)convert; return TrackAdapter_getView((TrackAdapter *)u, pos, NULL, NULL); }
