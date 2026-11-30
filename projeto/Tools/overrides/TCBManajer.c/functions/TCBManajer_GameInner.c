static void TCBManajer_GameInner(TCBManajer *self, GlobalWork * var1, int32_t var2) {
    if ((Utility_ShowCase() && (!J2CList_contains(TCBManajer_DebugValue, (void *)(var2))))) {
        {
        J2CList_add(TCBManajer_DebugValue, J2C_box(var2));
        Utility_showToast__1(J2C_concat("case ", Str_valueOfI((int32_t)(var2))));
        }
    }
    if (((var1->debugValue != (-1)) && (var1 != NULL))) {
        {
        int32_t value = var1->debugValue;
        int32_t value2 = var1->debugValue2;
        (var1->debugValue = (-1));
        (var1->debugValue2 = 0);
        if ((TCBManajer_tcbNow != NULL)) {
            {
            (TCBManajer_tcbNow->md = value);
            (TCBManajer_tcbNow->lp = value2);
            (var2 = value);
            TCBManajer__TKilx(self, var1, 8193, 65535);
            }
        }
        }
    }
    if ((TCBManajer_md != (-1))) {
        {
        (TCBManajer_md2 = var2);
        (TCBManajer_tcbNow->md = TCBManajer_md);
        (TCBManajer_tcbNow->lp = 0);
        (var2 = TCBManajer_md);
        (TCBManajer_md = (-1));
        }
    }
    if (((CharT_synchrospeed != 0) && (var2 == 1014))) {
        (CharT_synchrospeed = 0);
    }
    if (((((((var2 == 1012) || (var2 == 1013)) || (var2 == 1014)) || (var2 == 1016)) || (var2 == 1017)) || (var2 == 1018))) {
        {
        NewMenu_bind(TCBManajer_tcbNow);
        NewMenu_bindManager(self);
        /* J2C_REVIEW: try/catch aproximado */
        NewMenu_logic(var1, var2);
        J2C_TODO("try/catch não traduzido", "Throwable");
        }
    } else if ((NewMenu_hasAnos() && NewMenu_isBound(TCBManajer_tcbNow))) {
        {
        /* J2C_REVIEW: try/catch aproximado */
        NewMenu_logic(var1, var2);
        J2C_TODO("try/catch não traduzido", "Throwable");
        }
    }
    if ((var2 == 1014)) {
        {
        TCBManajer_MyMenus(self, var1, var2);
        return;
        }
    }
    if (((var2 >= 675) && (var2 <= 730))) {
        {
        TCBManajer_Game1(self, var1, var2);
        }
    } else if (((var2 >= 731) && (var2 <= 795))) {
        {
        TCBManajer_Game2(self, var1, var2);
        }
    } else if (((var2 >= 1) && (var2 <= 24))) {
        {
        TCBManajer_Game17(self, var1, var2);
        }
    } else if (((var2 >= 25) && (var2 <= 42))) {
        {
        TCBManajer_Game8(self, var1, var2);
        }
    } else if (((var2 >= 796) && (var2 <= 844))) {
        {
        TCBManajer_Game4(self, var1, var2);
        }
    } else if (((var2 >= 862) && (var2 <= 895))) {
        {
        TCBManajer_Game5(self, var1, var2);
        }
    } else if (((var2 >= 896) && (var2 <= 942))) {
        {
        TCBManajer_Game6(self, var1, var2);
        }
    } else if (((var2 >= 943) && (var2 <= 997))) {
        {
        TCBManajer_Game7(self, var1, var2);
        }
    } else if (((var2 >= 998) && (var2 <= 1080))) {
        {
        TCBManajer_Game3(self, var1, var2);
        }
    } else if (((var2 >= 1081) && (var2 <= 1121))) {
        {
        TCBManajer_Game16(self, var1, var2);
        }
    } else if (((var2 >= 43) && (var2 <= 121))) {
        {
        TCBManajer_Game9(self, var1, var2);
        }
    } else if (((var2 >= 427) && (var2 <= 628))) {
        {
        TCBManajer_Game10(self, var1, var2);
        }
    } else if (((var2 >= 845) && (var2 <= 861))) {
        {
        TCBManajer_Game11(self, var1, var2);
        }
    } else if (((var2 >= 184) && (var2 <= 292))) {
        {
        TCBManajer_Game12(self, var1, var2);
        }
    } else if (((var2 >= 122) && (var2 <= 183))) {
        {
        TCBManajer_Game13(self, var1, var2);
        }
    } else if (((var2 >= 293) && (var2 <= 426))) {
        {
        TCBManajer_Game14(self, var1, var2);
        }
    } else if (((var2 >= 629) && (var2 <= 674))) {
        {
        TCBManajer_Game15(self, var1, var2);
        }
    } else if (((var2 >= 1122) && (var2 <= 1128))) {
        {
        TCBManajer_Game18(self, var1, var2);
        }
    }
}
