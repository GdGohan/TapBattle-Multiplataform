/* completo: inicializa os campos herdados de GameData (Java chama super()). */
Compiler *Compiler_new(void) {
    Compiler *self = (Compiler *)J2C_OBJECT_CALLOC(1, sizeof(Compiler));
    if (!self) return NULL;
    self->__cls = Compiler_CLSID;
    self->data = J2C_NEWARR2(int8_t *, 4, 0);
    self->iSoundCount = 0;
    self->imageList = J2CList_new();
    self->piGameData = NULL;
    self->fmtArr = NULL;
    self->fmtVal = false;
    self->piGameDataPos = NULL;
    self->piGameDataXSize = NULL;
    self->piGameDataYSize = NULL;
    self->sound = J2C_NEWARR2(int8_t *, 30, 0);
    self->sprite = NULL;
    self->models = J2CList_new();
    self->id = -1;
    self->imglistsize = 0;
    self->newimglistsize = 0;
    GameData___init((GameData *)self);
    Compiler___init(self);
    return self;
}
