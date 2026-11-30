package com.gdgohan.tapbattle.apk;

import android.graphics.RectF;
import android.util.Log;
import com.gdgohan.tapbattle.apk.GameData.SpriteData;
import com.gdgohan.tapbattle.apk.TCBManajer.AutoCardTask;
import ext.o;
import java.nio.ByteBuffer;
import java.nio.ByteOrder;
import java.nio.IntBuffer;
import java.nio.LongBuffer;
import java.nio.ShortBuffer;

public class TCBMan_2 extends TCBManajer {
   public static int MD;
   static final TCBMan_2.LogBuilder loge;

   private static byte[] $d2j$hex$3412bd5f$decode_B(String var0) {
      char[] var4 = var0.toCharArray();
      byte[] var5 = new byte[var0.length() / 2];

      for(int var3 = 0; var3 < var5.length; ++var3) {
         char var1 = var4[var3 * 2];
         char var2 = var4[var3 * 2 + 1];
         int var6;
         if (var1 >= '0' && var1 <= '9') {
            var6 = var1 - 48;
         } else if (var1 >= 'a' && var1 <= 'f') {
            var6 = var1 - 97 + 10;
         } else {
            if (var1 < 'A' || var1 > 'F') {
               throw new RuntimeException();
            }

            var6 = var1 - 65 + 10;
         }

         int var7;
         if (var2 >= '0' && var2 <= '9') {
            var7 = var2 - 48;
         } else if (var2 >= 'a' && var2 <= 'f') {
            var7 = var2 - 97 + 10;
         } else {
            if (var2 < 'A' || var2 > 'F') {
               throw new RuntimeException();
            }

            var7 = var2 - 65 + 10;
         }

         var5[var3] = (byte)(var7 | var6 << 4);
      }

      return var5;
   }

   private static int[] $d2j$hex$3412bd5f$decode_I(String var0) {
      byte[] var2 = $d2j$hex$3412bd5f$decode_B(var0);
      ByteBuffer var1 = ByteBuffer.wrap(var2);
      var1.order(ByteOrder.LITTLE_ENDIAN);
      IntBuffer var4 = var1.asIntBuffer();
      int[] var3 = new int[var2.length / 4];
      var4.get(var3);
      return var3;
   }

   private static long[] $d2j$hex$3412bd5f$decode_J(String var0) {
      byte[] var2 = $d2j$hex$3412bd5f$decode_B(var0);
      ByteBuffer var1 = ByteBuffer.wrap(var2);
      var1.order(ByteOrder.LITTLE_ENDIAN);
      LongBuffer var4 = var1.asLongBuffer();
      long[] var3 = new long[var2.length / 8];
      var4.get(var3);
      return var3;
   }

   private static short[] $d2j$hex$3412bd5f$decode_S(String var0) {
      byte[] var1 = $d2j$hex$3412bd5f$decode_B(var0);
      ByteBuffer var2 = ByteBuffer.wrap(var1);
      var2.order(ByteOrder.LITTLE_ENDIAN);
      ShortBuffer var3 = var2.asShortBuffer();
      short[] var4 = new short[var1.length / 2];
      var3.get(var4);
      return var4;
   }

   static {
      loge = new TCBMan_2.LogBuilder();
   }

   public TCBMan_2() {
      if (AndroidData.privatee2.equals("originalpriv")) {
         try {
            this.strDataFolder2 = Utility.getStringArrayFromO(); //(String[]) ext.o.class.getField("a").get(null);
         } catch (Exception e) {
         }
      } else {
            this.strDataFolder2 = GlobalH.dataFolder;
      }
   }

   public void AddBP(GlobalWork var1, int var2) {
   }

   void AddBall(GlobalWork var1, int var2, int var3) {
      var3 += this.GetBall(var1, var2);
      var2 = (var2 << 1) + 12445;
      ConfigData[var2] = (byte)var3;
      ConfigData[var2 + 1] = (byte)(var3 >> 8);
   }

   void AddBallLine(GlobalWork var1) {
      int var2 = this.GetBallLine(var1) + 1;
      ConfigData[12443] = (byte)var2;
      ConfigData[12444] = (byte)(var2 >> 8);
   }

   boolean AddCard(GlobalWork var1, int var2, int var3) {
      boolean var4 = false;
      var2 += 11000;
      byte[] var5 = ConfigData;
      var5[var2] = (byte)(var5[var2] + var3);
      if (ConfigData[var2] < 0) {
         ConfigData[var2] = 0;
      }

      if (ConfigData[var2] > 11) {
         ConfigData[var2] = 11;
         var4 = true;
      }

      return var4;
   }

   public void AddRP(GlobalWork var1, int var2, int var3) {
   }

   public void AddScore(GlobalWork var1, int var2, int var3) {
      int[] var4 = Score;
      var4[var2] += var3;
      if (Score[var2] > 9999900) {
         Score[var2] = 9999900;
      }

   }

   void AddTicket(GlobalWork var1, int var2) {
      short var3 = 9999;
      int var4 = this.GetTicket(var1) + var2;
      var2 = var4;
      if (var4 < 0) {
         var2 = 0;
      }

      if (var2 > 9999) {
         var2 = var3;
      }

      ConfigData[12523] = (byte)var2;
      ConfigData[12524] = (byte)(var2 >> 8);
   }

   public void AttackEnd(GlobalWork var1) {
      int var2 = tcbNow._work[0];
      this.CmdClear(var1, var2);
      PlayerAttack[var2] = 0;
      CancelTime[var2] = 0;
      tcbNow.iHitStop = 0;
      DamageMove[var2] = 0;
      BulletAction[var2][0] = 0;
      PlayerAttack[var2] = 0;
      SpecialKind[var2] = 0;
      SpecialType[var2] = 0;
      RushCount[var2] = 0;
      OldLifeWait[var2] = 0;
      HitFocusTarget[var2] = -1;
      if (iPlayMode == 2) {
         Life[var2] = PlayerLife[var2];
         Score[1 - var2] = 0;
         iScoreClearCounter = 0;
      }

      if (this.MissionLifeCheck(var1, var2, iStage) != 0) {
         Life[var2] = PlayerLife[var2];
      }

   }

   public void AutoCard(GlobalWork var1, int var2, int var3, int var4) {
      this.InitAutoCardBuf(var1, var3, var4, 0);
      iCardBufVal = 0;

      for(var2 = 0; var2 < 8; ++var2) {
         iCardWork[0][var2] = 0;
         iCardWork[1][var2] = 0;
      }

      this.iCardAutoType = var4;
      this.iCardAutoCostMax = var3;
      this.iCardAutoBaseIndex = 0;
      this.iAC_Pos = 0;

      for(var2 = 0; var2 < 8; ++var2) {
         iAC_Cost[var2] = 0;
         iAC_Val[var2] = 0;
         iAC_Index[var2] = 0;
      }

   }

   public int AutoCardCheck(GlobalWork var1, int var2) {
      byte var4 = 1;
      int var3 = 0;

      byte var5;
      while(true) {
         if (var3 >= 8) {
            var5 = 0;
            break;
         }

         if (iCardWork[1][var3] == var2) {
            var5 = var4;
            break;
         }

         ++var3;
      }

      return var5;
   }

   public boolean AutoCardFinish(GlobalWork var1, int var2) {
      boolean var5 = false;
      boolean var4;
      if (this.iCardAutoBaseIndex < iCardBufCount) {
         var4 = var5;
         if (this.AutoCardSet(var1, this.iCardAutoBaseIndex)) {
            this.iAC_Pos = 0;
            ++this.iCardAutoBaseIndex;
            iAC_Index[0] = this.iCardAutoBaseIndex;
            var4 = var5;
         }
      } else {
         for(int var3 = 0; var3 < 8; ++var3) {
            this.SetCardNo(var1, var2, var3, iCardWork[0][var3]);
         }

         var4 = true;
      }

      return var4;
   }

   public void AutoCardFlash(GlobalWork var1, int var2) {
      if (iCardBufVal < var2) {
         iCardBufVal = var2;
         System.arraycopy(iCardWork[1], 0, iCardWork[0], 0, 8);
      }

   }

   public boolean AutoCardSet(GlobalWork var1, int var2) {
      int var6 = iAC_Index[this.iAC_Pos];
      int var4 = iAC_Cost[this.iAC_Pos];
      int var5 = iAC_Val[this.iAC_Pos];
      int var3 = iAC_Index[this.iAC_Pos];

      boolean var8;
      while(true) {
         if (var3 >= iCardBufCount) {
            iCardWork[1][this.iAC_Pos] = 0;
            this.AutoCardFlash(var1, var5);
            --this.iAC_Pos;
            if (this.iAC_Pos <= 0) {
               var8 = true;
            } else {
               var8 = false;
            }
            break;
         }

         iCardWork[1][this.iAC_Pos] = iCardBuf[var3];
         short var7 = (short)((this.pGameData.piGameData[this.pGameData.piGameDataPos[iCardBuf[var3] + 170] + this.pGameData.piGameDataXSize[iCardBuf[var3] + 170] * 48 + (bCardLevelBuf[var3] << 1) + 1] & 255) << 8 | this.pGameData.piGameData[this.pGameData.piGameDataPos[iCardBuf[var3] + 170] + this.pGameData.piGameDataXSize[iCardBuf[var3] + 170] * 48 + (bCardLevelBuf[var3] << 1)] & 255);
         switch(this.iCardAutoType) {
         case 0:
            var2 = (short)((this.pGameData.piGameData[this.pGameData.piGameDataPos[iCardBuf[var3] + 170] + this.pGameData.piGameDataXSize[iCardBuf[var3] + 170] * 50 + (bCardLevelBuf[var3] << 1) + 1] & 255) << 8 | this.pGameData.piGameData[this.pGameData.piGameDataPos[iCardBuf[var3] + 170] + this.pGameData.piGameDataXSize[iCardBuf[var3] + 170] * 50 + (bCardLevelBuf[var3] << 1)] & 255) + (short)((this.pGameData.piGameData[this.pGameData.piGameDataPos[iCardBuf[var3] + 170] + this.pGameData.piGameDataXSize[iCardBuf[var3] + 170] * 52 + (bCardLevelBuf[var3] << 1) + 1] & 255) << 8 | this.pGameData.piGameData[this.pGameData.piGameDataPos[iCardBuf[var3] + 170] + this.pGameData.piGameDataXSize[iCardBuf[var3] + 170] * 52 + (bCardLevelBuf[var3] << 1)] & 255) + ((short)((this.pGameData.piGameData[this.pGameData.piGameDataPos[iCardBuf[var3] + 170] + this.pGameData.piGameDataXSize[iCardBuf[var3] + 170] * 6 + (bCardLevelBuf[var3] << 1) + 1] & 255) << 8 | this.pGameData.piGameData[this.pGameData.piGameDataPos[iCardBuf[var3] + 170] + this.pGameData.piGameDataXSize[iCardBuf[var3] + 170] * 6 + (bCardLevelBuf[var3] << 1)] & 255) << 9) + ((short)((this.pGameData.piGameData[this.pGameData.piGameDataPos[iCardBuf[var3] + 170] + this.pGameData.piGameDataXSize[iCardBuf[var3] + 170] * 12 + (bCardLevelBuf[var3] << 1) + 1] & 255) << 8 | this.pGameData.piGameData[this.pGameData.piGameDataPos[iCardBuf[var3] + 170] + this.pGameData.piGameDataXSize[iCardBuf[var3] + 170] * 12 + (bCardLevelBuf[var3] << 1)] & 255) << 9);
            break;
         case 1:
            var2 = (short)((this.pGameData.piGameData[this.pGameData.piGameDataPos[iCardBuf[var3] + 170] + this.pGameData.piGameDataXSize[iCardBuf[var3] + 170] * 50 + (bCardLevelBuf[var3] << 1) + 1] & 255) << 8 | this.pGameData.piGameData[this.pGameData.piGameDataPos[iCardBuf[var3] + 170] + this.pGameData.piGameDataXSize[iCardBuf[var3] + 170] * 50 + (bCardLevelBuf[var3] << 1)] & 255) + (short)((this.pGameData.piGameData[this.pGameData.piGameDataPos[iCardBuf[var3] + 170] + this.pGameData.piGameDataXSize[iCardBuf[var3] + 170] * 6 + (bCardLevelBuf[var3] << 1) + 1] & 255) << 8 | this.pGameData.piGameData[this.pGameData.piGameDataPos[iCardBuf[var3] + 170] + this.pGameData.piGameDataXSize[iCardBuf[var3] + 170] * 6 + (bCardLevelBuf[var3] << 1)] & 255) * 1000;
            break;
         default:
            var2 = (short)((this.pGameData.piGameData[this.pGameData.piGameDataPos[iCardBuf[var3] + 170] + this.pGameData.piGameDataXSize[iCardBuf[var3] + 170] * 52 + (bCardLevelBuf[var3] << 1) + 1] & 255) << 8 | this.pGameData.piGameData[this.pGameData.piGameDataPos[iCardBuf[var3] + 170] + this.pGameData.piGameDataXSize[iCardBuf[var3] + 170] * 52 + (bCardLevelBuf[var3] << 1)] & 255) + (short)((this.pGameData.piGameData[this.pGameData.piGameDataPos[iCardBuf[var3] + 170] + this.pGameData.piGameDataXSize[iCardBuf[var3] + 170] * 12 + (bCardLevelBuf[var3] << 1) + 1] & 255) << 8 | this.pGameData.piGameData[this.pGameData.piGameDataPos[iCardBuf[var3] + 170] + this.pGameData.piGameDataXSize[iCardBuf[var3] + 170] * 12 + (bCardLevelBuf[var3] << 1)] & 255) * 1000;
         }

         if (var4 + var7 <= this.iCardAutoCostMax) {
            var3 = var6 + 1;
            if (this.iAC_Pos < 7) {
               iAC_Index[this.iAC_Pos] = var3;
               ++this.iAC_Pos;
               iAC_Cost[this.iAC_Pos] = var4 + var7;
               iAC_Val[this.iAC_Pos] = var2 + var5;
               iAC_Index[this.iAC_Pos] = var3;
            } else {
               iAC_Index[this.iAC_Pos] = var3;
               this.AutoCardFlash(var1, var5 + var2);
               iCardWork[1][this.iAC_Pos] = 0;
            }

            var8 = false;
            break;
         }

         if (var4 + var7 > this.iCardAutoCostMax) {
            iCardWork[1][this.iAC_Pos] = 0;
            this.AutoCardFlash(var1, var5);
            iAC_Index[this.iAC_Pos] = var6 + 1;
            var8 = false;
            break;
         }

         ++var3;
      }

      return var8;
   }

   public void BuyAppFree(GlobalWork var1) {
      ConfigData[12534] = 1;
      this._FILESave(var1);
   }

   void BuyCardPack(GlobalWork var1, int var2) {
      int var3 = var2 / 8 + 12535;
      byte[] var4 = ConfigData;
      var4[var3] = (byte)(var4[var3] | 1 << var2 % 8);
      this._FILESave(var1);
   }

   public void BuyCharctor(GlobalWork var1, int var2) {
      ConfigData[var2 * 100 + 30 + 1] = 1;
      ConfigData[var2 * 100 + 30 + 85] = 1;
      this._FILESave(var1);
   }

   boolean CPUNoCheck(GlobalWork var1, int var2) {
      boolean var6 = false;
      short[] var7 = this.pGameData.piGameData;
      int var3 = this.pGameData.piGameDataPos[145];
      int var4 = this.pGameData.piGameDataXSize[145];
      boolean var5 = var6;
      if (var7[var3 + 0] != var2) {
         var7 = this.pGameData.piGameData;
         var3 = this.pGameData.piGameDataPos[145];
         var4 = this.pGameData.piGameDataXSize[145];
         if (var7[var3 + 0 + 1] == var2) {
            var5 = var6;
         } else {
            var5 = var6;
            if (PlayerType[0] != var2) {
               var5 = true;
            }
         }
      }

      return var5;
   }

   public void CREATE_STRING(GlobalWork var1, int var2, int var3, int var4, int var5, int var6, int var7, int var8, int var9, int var10, int var11, int var12, int var13, int var14, int var15, int var16) {
      int var17 = 0;

      int var18;
      int var19;
      int var20;
      int var21;
      short[] var23;
      for(var18 = 0; var18 < var2; ++var18) {
         var23 = this.pGameData.piGameData;
         var19 = this.pGameData.piGameDataPos[7];
         var20 = this.pGameData.piGameDataXSize[7];
         short var28 = var23[var19 + 0 + var17];
         var23 = this.pGameData.piGameData;
         var19 = this.pGameData.piGameDataPos[7];
         var21 = this.pGameData.piGameDataXSize[7];
         var17 += ((var28 & 255) << 8 | var23[var19 + 0 + var17 + 1] & 255) + 2;
      }

      int var22;
      label47: {
         var23 = this.pGameData.piGameData;
         var2 = this.pGameData.piGameDataPos[7];
         var18 = this.pGameData.piGameDataXSize[7];
         short var26 = var23[var2 + 0 + var17];
         var23 = this.pGameData.piGameData;
         var18 = this.pGameData.piGameDataPos[7];
         var19 = this.pGameData.piGameDataXSize[7];
         var22 = var23[var18 + 0 + var17 + 1] & 255 | (var26 & 255) << 8;
         var17 += 2;
         var20 = var8;
         if ((var7 & 128) != 0) {
            var19 = 240 - var16 * var22 / 2 << 16;
            var2 = var8;
            if (var8 == 0) {
               var2 = var19;
            }

            var20 = var2;
            if (var10 == 0) {
               byte var27 = 0;
               var21 = var17;
               var18 = var17;
               var17 = var2;
               var2 = var27;
               var10 = var19;

               while(true) {
                  var8 = var10;
                  var19 = var2;
                  var20 = var17;
                  if (var2 >= var22) {
                     break label47;
                  }

                  var8 = var21 + 1;
                  var23 = this.pGameData.piGameData;
                  var19 = this.pGameData.piGameDataPos[7];
                  var18 = this.pGameData.piGameDataXSize[7];
                  var19 = var23[var21 + var19 + 0] & 255;
                  if (var19 != 32) {
                     TCB var24 = this._TaskMake(var1, 805, var3);
                     var24._work[0] = var4;
                     int[] var30 = var24._work;
                     short[] var25 = this.pGameData.piGameData;
                     var18 = this.pGameData.piGameDataPos[8];
                     var20 = this.pGameData.piGameDataXSize[8];
                     var30[1] = var25[var19 + var18 + 0] + var5;
                     var24._work[2] = var6;
                     var24._work[3] = var7;
                     var24._work[4] = var17;
                     var24._work[5] = var9;
                     var24._work[6] = var10;
                     var24._work[7] = var11;
                     var24._work[8] = var12;
                     var24._work[9] = var13;
                     var24._work[10] = var14;
                     var24._work[11] = var15;
                  }

                  var19 = var17 + (var16 << 16);
                  var17 = var10;
                  if (var19 != var10) {
                     var17 = var10 + (var16 << 16);
                  }

                  ++var2;
                  var21 = var8;
                  var10 = var17;
                  var18 = var8;
                  var17 = var19;
               }
            }
         }

         var19 = 0;
         var8 = var10;
      }

      for(var18 = var17; var19 < var22; var8 = var2) {
         var23 = this.pGameData.piGameData;
         var10 = this.pGameData.piGameDataPos[7];
         var2 = this.pGameData.piGameDataXSize[7];
         var17 = var23[var10 + 0 + var18] & 255;
         if (var17 != 32) {
            TCB var31 = this._TaskMake(var1, 805, var3);
            var31._work[0] = var4;
            int[] var29 = var31._work;
            var23 = this.pGameData.piGameData;
            var10 = this.pGameData.piGameDataPos[8];
            var2 = this.pGameData.piGameDataXSize[8];
            var29[1] = var23[var17 + var10 + 0] + var5;
            var31._work[2] = var6;
            var31._work[3] = var7;
            var31._work[4] = var20;
            var31._work[5] = var9;
            var31._work[6] = var8;
            var31._work[7] = var11;
            var31._work[8] = var12;
            var31._work[9] = var13;
            var31._work[10] = var14;
            var31._work[11] = var15;
         }

         var20 += var16 << 16;
         var2 = var8;
         if (var20 != var8) {
            var2 = var8 + (var16 << 16);
         }

         ++var18;
         ++var19;
      }

   }

   void CardGDTString(GlobalWork var1, int var2, int var3, int var4, int var5, int var6, int var7, int var8, int var9, int var10, int var11) {
      this.SetString(var1, var4, var3, var2, 1, var5, var6, var7, var8, var9, var10, var11, 0);
   }

   public int CardPutCheck(GlobalWork var1, int var2, int var3) {
      byte var6 = 0;
      int var4 = 0;

      byte var5;
      while(true) {
         var5 = var6;
         if (var4 >= 8) {
            break;
         }

         if (this.GetCardNo(var1, var2, var4) == var3) {
            var5 = 1;
            break;
         }

         ++var4;
      }

      return var5;
   }

   public void CardPutClear(GlobalWork var1) {
      for(int var2 = 0; var2 < 90; ++var2) {
         for(int var3 = 0; var3 < 8; ++var3) {
            this.SetCardNo(var1, var2, var3, 0);
         }
      }

   }

   public int CardPutCount(GlobalWork var1, int var2) {
      int var4 = 0;

      int var5;
      for(int var3 = 0; var3 < 8; var4 = var5) {
         var5 = var4;
         if (this.GetCardNo(var1, var2, var3) != 0) {
            var5 = var4 + 1;
         }

         ++var3;
      }

      return var4;
   }

   public void CardRefresh(GlobalWork var1, int var2) {
      for(int var3 = 0; var3 < 8; ++var3) {
         if (ConfigData[this.GetCardNo(var1, var2, var3) + 11000] == 0) {
            this.SetCardNo(var1, var2, var3, 0);
         }
      }

   }

   boolean CharGDTString(GlobalWork var1, int var2, int var3, int var4, int var5, int var6, int var7, int var8, int var9, int var10) {
      this.SetString(var1, var3, 0, var2, 3, var4, var5, var6, var7, var8, var9, var10, 0);
      return true;
   }

   int CharOpen(GlobalWork var1, int var2) {
      byte var3 = 1;
      var2 = var2 * 100 + 30 + 85;
      byte var4;
      if (ConfigData[var2] != 0) {
         var4 = 0;
      } else {
         ConfigData[var2] = 1;
         var4 = var3;
      }

      return var4;
   }

   boolean Check2Byte(int var1) {
      boolean var2;
      if (var1 >= 32 && (var1 < 128 || var1 > 160) && var1 < 224) {
         var2 = false;
      } else {
         var2 = true;
      }

      return var2;
   }

   public boolean CheckBack(GlobalWork var1, int var2, int var3, int var4) {
      boolean var6 = true;
      boolean var5;
      if (!bDrawLoading) {
         if (var2 > -10 && var2 < 100 && var3 > 0 && var3 < 48) {
            var5 = var6;
            if (var4 != 0) {
               return var5;
            }
         }

         if (bBackKeyPush) {
            var5 = var6;
            if (iBackKeyType == 0) {
               return var5;
            }
         }

         if (bBackKeyPush && iBackKeyType == 1 && bPause) {
            var5 = var6;
            return var5;
         }
      }

      var5 = false;
      return var5;
   }

   boolean CheckBall(GlobalWork var1, int var2, int var3, int var4, int var5, int var6, int var7, int var8, int var9, int var10, int var11, boolean var12) {
      boolean var13 = false;
      var11 = this.GetBallLine(var1);
      if (var11 >= 11) {
         var12 = false;
      } else {
         for(var3 = 0; var3 < 7; ++var3) {
            BallGetCount[var3] = 0;
         }

         if (this.isMission(var1) == 0 && iPlayMode != 8) {
            if (var9 > 7) {
               var12 = false;
            } else {
               BallGetCount[var9 - 1] = 1;
               var12 = true;
            }
         } else {
            var9 = var11 * 7;
            var3 = 0;

            while(true) {
               var12 = var13;
               if (var3 >= 7) {
                  break;
               }

               var12 = var13;
               if (var11 >= this.GetBall(var1, var3)) {
                  var12 = var13;
                  if ((short)((this.pGameData.piGameData[this.pGameData.piGameDataPos[153] + (var9 + var3 << 1) * this.pGameData.piGameDataXSize[153] + 1] & 255) << 8 | this.pGameData.piGameData[this.pGameData.piGameDataPos[153] + (var9 + var3 << 1) * this.pGameData.piGameDataXSize[153]] & 255) == var2 + 1) {
                     label84: {
                        if ((short)((this.pGameData.piGameData[this.pGameData.piGameDataPos[153] + (var9 + var3 << 1) * this.pGameData.piGameDataXSize[153] + 2 + 1] & 255) << 8 | this.pGameData.piGameData[this.pGameData.piGameDataPos[153] + (var9 + var3 << 1) * this.pGameData.piGameDataXSize[153] + 2] & 255) != 0) {
                           var12 = var13;
                           if ((short)((this.pGameData.piGameData[this.pGameData.piGameDataPos[153] + (var9 + var3 << 1) * this.pGameData.piGameDataXSize[153] + 2 + 1] & 255) << 8 | this.pGameData.piGameData[this.pGameData.piGameDataPos[153] + (var9 + var3 << 1) * this.pGameData.piGameDataXSize[153] + 2] & 255) != var4 + 1) {
                              break label84;
                           }
                        }

                        if ((short)((this.pGameData.piGameData[this.pGameData.piGameDataPos[153] + (var9 + var3 << 1) * this.pGameData.piGameDataXSize[153] + 4 + 1] & 255) << 8 | this.pGameData.piGameData[this.pGameData.piGameDataPos[153] + (var9 + var3 << 1) * this.pGameData.piGameDataXSize[153] + 4] & 255) != 0) {
                           var12 = var13;
                           if ((short)((this.pGameData.piGameData[this.pGameData.piGameDataPos[153] + (var9 + var3 << 1) * this.pGameData.piGameDataXSize[153] + 4 + 1] & 255) << 8 | this.pGameData.piGameData[this.pGameData.piGameDataPos[153] + (var9 + var3 << 1) * this.pGameData.piGameDataXSize[153] + 4] & 255) * 100 > var5) {
                              break label84;
                           }
                        }

                        if ((short)((this.pGameData.piGameData[this.pGameData.piGameDataPos[153] + (var9 + var3 << 1) * this.pGameData.piGameDataXSize[153] + 6 + 1] & 255) << 8 | this.pGameData.piGameData[this.pGameData.piGameDataPos[153] + (var9 + var3 << 1) * this.pGameData.piGameDataXSize[153] + 6] & 255) != 0) {
                           var12 = var13;
                           if ((short)((this.pGameData.piGameData[this.pGameData.piGameDataPos[153] + (var9 + var3 << 1) * this.pGameData.piGameDataXSize[153] + 6 + 1] & 255) << 8 | this.pGameData.piGameData[this.pGameData.piGameDataPos[153] + (var9 + var3 << 1) * this.pGameData.piGameDataXSize[153] + 6] & 255) > var6) {
                              break label84;
                           }
                        }

                        if ((short)((this.pGameData.piGameData[this.pGameData.piGameDataPos[153] + (var9 + var3 << 1) * this.pGameData.piGameDataXSize[153] + 8 + 1] & 255) << 8 | this.pGameData.piGameData[this.pGameData.piGameDataPos[153] + (var9 + var3 << 1) * this.pGameData.piGameDataXSize[153] + 8] & 255) != 0) {
                           var12 = var13;
                           if (var7 == 1) {
                              break label84;
                           }
                        }

                        if ((short)((this.pGameData.piGameData[this.pGameData.piGameDataPos[153] + (var9 + var3 << 1) * this.pGameData.piGameDataXSize[153] + 10 + 1] & 255) << 8 | this.pGameData.piGameData[this.pGameData.piGameDataPos[153] + (var9 + var3 << 1) * this.pGameData.piGameDataXSize[153] + 10] & 255) != 0) {
                           var12 = var13;
                           if ((short)((this.pGameData.piGameData[this.pGameData.piGameDataPos[153] + (var9 + var3 << 1) * this.pGameData.piGameDataXSize[153] + 10 + 1] & 255) << 8 | this.pGameData.piGameData[this.pGameData.piGameDataPos[153] + (var9 + var3 << 1) * this.pGameData.piGameDataXSize[153] + 10] & 255) <= var8) {
                              break label84;
                           }
                        }

                        if ((short)((this.pGameData.piGameData[this.pGameData.piGameDataPos[153] + (var9 + var3 << 1) * this.pGameData.piGameDataXSize[153] + 16 + 1] & 255) << 8 | this.pGameData.piGameData[this.pGameData.piGameDataPos[153] + (var9 + var3 << 1) * this.pGameData.piGameDataXSize[153] + 16] & 255) != 0) {
                           var12 = var13;
                           if (var10 != 8) {
                              break label84;
                           }
                        }

                        if ((short)((this.pGameData.piGameData[this.pGameData.piGameDataPos[153] + (var9 + var3 << 1) * this.pGameData.piGameDataXSize[153] + 16 + 1] & 255) << 8 | this.pGameData.piGameData[this.pGameData.piGameDataPos[153] + (var9 + var3 << 1) * this.pGameData.piGameDataXSize[153] + 16] & 255) == 0) {
                           var12 = var13;
                           if (var10 == 8) {
                              break label84;
                           }
                        }

                        BallGetCount[var3] = 1;
                        var12 = true;
                     }
                  }
               }

               ++var3;
               var13 = var12;
            }
         }
      }

      return var12;
   }

   boolean CheckBallLine(GlobalWork var1) {
      boolean var4 = false;
      int var3 = this.GetBallLine(var1);
      int var2 = 0;

      while(true) {
         if (var2 >= 7) {
            var4 = true;
            break;
         }

         if (var3 >= this.GetBall(var1, var2)) {
            break;
         }

         ++var2;
      }

      return var4;
   }

   boolean CheckCardFiles(GlobalWork var1, int var2) {
      boolean var3;
      if (var2 >= 0 && Utility.checkFile(var1.context, this.strDataFolder2[16] + Utility.InttoString(3, var2) + ".pac")) {
         var3 = true;
      } else {
         var3 = false;
      }

      return var3;
   }

   boolean CheckCardPackFiles(GlobalWork var1, int var2) {
      boolean var4 = false;
      int var3 = 0;

      while(true) {
         if (var3 >= 10) {
            var4 = true;
            break;
         }

         if (!this.CheckCardFiles(var1, var2 * 10 + 1 + var3)) {
            break;
         }

         ++var3;
      }

      return var4;
   }

   boolean CheckCharctorFiles(GlobalWork var1, int var2) {
      boolean var4 = false;
      boolean var3;
      if (var2 < 0) {
         var3 = var4;
      } else {
         var3 = var4;
         if (Utility.checkFile(var1.context, this.strDataFolder2[6] + Utility.InttoString(2, var2) + ".pac")) {
            var3 = var4;
            if (Utility.checkFile(var1.context, this.strDataFolder2[7] + Utility.InttoString(2, var2) + ".pac")) {
               var3 = var4;
               if (Utility.checkFile(var1.context, this.strDataFolder2[8] + Utility.InttoString(4, var2) + ".pac")) {
                  var3 = true;
               }
            }
         }
      }

      return var3;
   }

   boolean CheckDefaultCharctor(GlobalWork var1, int var2) {
      boolean var5 = false;
      int var3 = 0;

      boolean var4;
      while(true) {
         var4 = var5;
         if (var3 >= this.pGameData.piGameDataYSize[158]) {
            break;
         }

         if (this.pGameData.piGameData[this.pGameData.piGameDataPos[158] + this.pGameData.piGameDataXSize[158] * var3] == var2) {
            var4 = true;
            break;
         }

         ++var3;
      }

      return var4;
   }

   public boolean CheckDownBtn(GlobalWork var1, int var2, int var3, int var4) {
      boolean var5;
      if (var2 > 410 && var2 < 480 && var3 > 280 && var3 < 320 && var4 != 0) {
         var5 = true;
      } else {
         var5 = false;
      }

      return var5;
   }

   public boolean CheckRightBtn(GlobalWork var1, int var2, int var3, int var4) {
      boolean var5;
      if (var2 > 410 && var2 < 480 && var3 > 0 && var3 < 40 && var4 != 0) {
         var5 = true;
      } else {
         var5 = false;
      }

      return var5;
   }

   void ChrSePlay(GlobalWork var1, int var2) {
      if (objExec != null && objExec.se >= 0) {
         if (var2 == 1) {
            ObjReq var3 = objExec;
            var3.se += this.ChrSoundCount[3];
         }

         iReqSENo = objExec.se;
         this.PushSE(var1, objExec.se);
         objExec.se = -1;
      }

   }

   void ClearCharDL(GlobalWork var1, int var2) {
      ConfigData[var2 * 100 + 30 + 2] = 0;
      ConfigData[var2 * 100 + 30 + 3] = 0;
      this._FILESave(var1);
   }

   void ClearCharDLALL(GlobalWork var1) {
      for(int var2 = 0; var2 < 90; ++var2) {
         ConfigData[var2 * 100 + 30 + 2] = 0;
         ConfigData[var2 * 100 + 30 + 3] = 0;
      }

      this._FILESave(var1);
   }

   public void ClearDLInit(GlobalWork var1) {
      if (ConfigData[1] != 0) {
         ConfigData[1] = 0;
         this._FILESave(var1);
      }

   }

   public void CmdClear(GlobalWork var1, int var2) {
      for(int var3 = 0; var3 < 4; ++var3) {
         KeyBuf[var2][var3] = 0;
         KeyBufTime[var2][var3] = 0;
      }

      Dash[var2] = 0;
      Footwork[var2] = 0;
   }

   public void CopySentenceToConfigData(GlobalWork var1, int var2, int var3) {
   }

   public void CreateCamera(GlobalWork var1) {
      this.DeleteCamera(var1);
      this._TaskMake(var1, 630, 12544);
      this._TaskMake(var1, 519, 12544);
      this._TaskMake(var1, 28, 12544);
      this._TaskMake(var1, 30, 12545)._work[10] = 9;
      TCB var2 = this._TaskMake(var1, 26, 12545);
      var2._work[10] = 299;
      var2._work[11] = 0;
   }

   public boolean CreateFramebuffer(GlobalWork var1, int var2, int var3) {
      boolean var5 = false;
      boolean var4 = var5;
      if (var2 > 0) {
         if (var3 <= 0) {
            var4 = var5;
         } else {
            this.ReleaseFramebuffer(var1);
            this.osb = new offscreen();
            if (this.osb.Init(var1.gl, var2, var3)) {
               var4 = true;
            } else {
               this.ReleaseFramebuffer(var1);
               var4 = var5;
            }
         }
      }

      return var4;
   }

   public void CreateGamepad(GlobalWork var1, int var2) {
      this._TKilx(var1, 12656, 12703);
      TCB var4;
      if (iControlType[iPlayerNo] != 2) {
         var4 = this._TaskMake(var1, 37, 12660);
         var4._work[0] = 12288;
         var4._work[1] = var2;
      } else {
         TCB var3 = this._TaskMake(var1, 37, 12660);
         var3._work[0] = 12288;
         var3._work[1] = var2;
         var4 = this._TaskMake(var1, 32, 12657);
         var4._work[2] = var2;
         var4._work[3] = 1 - var2;
      }

   }

   public TCB CreatePanel(GlobalWork var1, int var2, int var3, int var4, int var5, int var6, int var7, int var8, int var9, int var10, int var11, int var12, int var13, int var14, int var15, int var16) {
      TCB var17 = this._TaskMake(var1, 805, var2);
      var17._work[0] = var3;
      var17._work[1] = var4;
      var17._work[2] = var5;
      var17._work[3] = var6;
      var17._work[4] = var7;
      var17._work[5] = var8;
      var17._work[6] = var9;
      var17._work[7] = var10;
      var17._work[8] = var11;
      var17._work[9] = var12;
      var17._work[10] = var13;
      var17._work[11] = var14;
      var17._work[12] = var15;
      var17._work[13] = var16;
      return var17;
   }

   public TCB CreatePanelSingle(GlobalWork var1, int var2, int var3, int var4, int var5, int var6, int var7, int var8) {
      TCB var9 = this._TaskMake(var1, 805, var2);
      var9._work[0] = var3;
      var9._work[1] = var4;
      var9._work[2] = var5;
      var9._work[3] = var6;
      var9._work[4] = var7 << 16;
      var9._work[5] = var8 << 16;
      var9._work[6] = 0;
      var9._work[7] = 0;
      var9._work[8] = 0;
      var9._work[9] = 0;
      var9._work[10] = 0;
      var9._work[11] = 0;
      var9._work[12] = 0;
      var9._work[13] = 0;
      return var9;
   }

   public void CreatePlayer(GlobalWork var1, int var2) {
      SynchroTamePer[var2] = 100;
      TCB var4 = this._TaskMake(var1, 863, var2 + 1 + 13568);
      var4._work[0] = var2;
      tcbPlayer[var2] = var4;
      this._TaskMake(var1, 936, var2 + 13696)._work[0] = var2;
      this._TaskMake(var1, 939, var2 + 13696)._work[0] = var2;
      iTCBReqNum[var2] = 0;
      BulletNum[var2] = 0;
      PlayerKey[var2] = 0;
      DamageMove[var2] = 0;
      ComboCount[var2] = 0;
      HitActNo[var2] = -1;
      DamageIndex[var2] = 0;
      DamageType[var2] = 0;
      OldLifeWait[var2] = 0;
      BulletAction[var2][0] = 0;
      OldLifeSet[var2] = false;
      ThrowDamage[var2] = false;
      SpecialType[var2] = 0;
      this.CmdClear(var1, var2);

      int var3;
      for(var3 = 0; var3 < 63; ++var3) {
         if (var3 == 62) {
            var4 = this._TaskMake(var1, 976, var2 + 13696);
         } else {
            var4 = this._TaskMake(var1, 976, var2 + 13696 + 2);
         }

         var4._work[0] = var2;
         var4._work[1] = var3;
         tcbAura[var2][var3] = var4;
         AuraAction[var2][var3] = 0;
      }

      for(var3 = 0; var3 < 30; ++var3) {
         var4 = this._TaskMake(var1, 978, var2 + 13696);
         var4._work[0] = var2;
         var4._work[1] = var3;
         BubbleAction[var2][var3] = 0;
      }

   }

   public void CreateValueObject(GlobalWork var1, int var2, int var3, int var4, int var5, int var6, int var7, int var8, int var9, int var10) {
      TCB var11 = this._TaskMake(var1, 829, var2);
      var11._work[0] = var3 << 16;
      var11._work[1] = var4 << 16;
      var11._work[2] = var5;
      var11._work[3] = var6;
      var11._work[4] = var7 << 16;
      var11._work[5] = var8;
      var11._work[6] = var9;
      var11._work[7] = var10;
      var11._work[8] = 5;
      var11._work[9] = 0;
   }

   public void CreateValueObjectB(GlobalWork var1, int var2, int var3, int var4, int var5, int var6, int var7, int var8, int var9, int var10, int var11, int var12) {
      TCB var13 = this._TaskMake(var1, 829, var2);
      var13._work[0] = var3 << 16;
      var13._work[1] = var4 << 16;
      var13._work[2] = var5;
      var13._work[3] = var6;
      var13._work[4] = var7 << 16;
      var13._work[5] = var8;
      var13._work[6] = var9;
      var13._work[7] = var10;
      var13._work[8] = var11;
      var13._work[9] = var12;
   }

   public void CreateWipeInOut(GlobalWork var1, int var2) {
      short var3 = 1;
      if (var2 != 1) {
         var3 = 254;
      }

      iFade = var3;
      this._TaskMake(var1, 831, 57344)._work[0] = var2;
      iFadeR = 0;
      iFadeG = 0;
      iFadeB = 0;
   }

   void DL_ClearData(GlobalWork var1) {
      Downloader.getInstance().Clear();
   }

   byte[] DL_GetData(GlobalWork var1) {
      return Downloader.getInstance().GetData();
   }

   int DL_GetError(GlobalWork var1) {
      return 0;
   }

   int DL_GetSize(GlobalWork var1) {
      return Downloader.getInstance().GetSize();
   }

   boolean DL_IsDownload(GlobalWork var1) {
      return Downloader.getInstance().isDownload();
   }

   void DL_SetAPI(GlobalWork var1, int var2) {
      Downloader.getInstance().SetAPI(0);
   }

   void DL_SetURL(GlobalWork var1, String var2) {
      Downloader.getInstance().SetURL(var2);
   }

   public void DamageEnd(GlobalWork var1) {
      int var2 = tcbNow._work[0];
      PlayerAttack[var2] = 0;
      SpecialKind[var2] = 0;
      SpecialType[var2] = 0;
      OldLifeWait[var2] = 0;
      DamageType[var2] = 0;
      DamageIndex[var2] = 0;
      ComboCount[1 - var2] = 0;
      HitActNo[var2] = -1;
      BulletAction[var2][0] = 0;
      ThrowDamage[var2] = false;
      DamageWall[var2] = false;
      DamageHitSpecialType[var2] = 20;
      HitFocusTarget[var2] = -1;
      if (iPlayMode == 2) {
         Life[var2] = PlayerLife[var2];
         Score[1 - var2] = 0;
         iScoreClearCounter = 0;
      }

      if (this.MissionLifeCheck(var1, var2, iStage) != 0) {
         Life[var2] = PlayerLife[var2];
      }

   }

   public void DebugSetLevel(GlobalWork var1, int var2, int var3) {
      var2 = var2 * 100 + 30 + 53;
      var3 = (var3 + 1) * 1000;
      ConfigData[var2] = (byte)(var3 >> 16);
      ConfigData[var2 + 1] = (byte)(var3 >> 8);
      ConfigData[var2 + 2] = (byte)var3;
      this._FILESave(var1);
   }

   public void DeleteCamera(GlobalWork var1) {
      this._TKilx(var1, 12544, 12568);
   }

   public void DeleteeGamepad(GlobalWork var1) {
      this._TKilx(var1, 12656, 12703);
   }

   public void Dispose(GlobalWork var1) {
      byte var3 = 0;

      label135: {
         boolean var10001;
         int var2;
         label136: {
            try {
               this.gl = var1.gl;
               if (this.ChrGameData == null) {
                  break label136;
               }
            } catch (Exception var16) {
               var10001 = false;
               break label135;
            }

            var2 = 0;

            while(true) {
               try {
                  if (var2 >= this.ChrGameData.length) {
                     break;
                  }

                  if (this.ChrGameData[var2] != null) {
                     this.ChrGameData[var2].Dispose(var1);
                     this.ChrGameData[var2] = null;
                  }
               } catch (Exception var15) {
                  var10001 = false;
                  break label135;
               }

               ++var2;
            }
         }

         try {
            if (this.pGameData != null) {
               this.pGameData.Dispose(var1);
               this.pGameData = null;
            }
         } catch (Exception var14) {
            var10001 = false;
            break label135;
         }

         try {
            if (this.pTextData != null) {
               this.pTextData.Dispose(var1);
               this.pTextData = null;
            }
         } catch (Exception var13) {
            var10001 = false;
            break label135;
         }

         for(var2 = 0; var2 < 31; ++var2) {
            try {
               Create[var2] = -1;
               CreatedAct[var2] = -1;
               LoadFilter[var2] = 0;
            } catch (Exception var12) {
               var10001 = false;
               break label135;
            }
         }

         label102: {
            try {
               if (this.stringTexture == null) {
                  break label102;
               }

               if (this.stringTexture[0] != null) {
                  this.stringTexture[0].Dispose(var1.gl);
                  this.stringTexture[0] = null;
               }
            } catch (Exception var11) {
               var10001 = false;
               break label135;
            }

            try {
               if (this.stringTexture[1] != null) {
                  this.stringTexture[1].Dispose(var1.gl);
                  this.stringTexture[1] = null;
               }
            } catch (Exception var10) {
               var10001 = false;
               break label135;
            }
         }

         try {
            this.stringTexture = null;
         } catch (Exception var9) {
            var10001 = false;
            break label135;
         }

         for(var2 = var3; var2 < 1170; ++var2) {
            try {
               this.TCBList[var2] = null;
            } catch (Exception var8) {
               var10001 = false;
               break label135;
            }
         }

         try {
            if (this.loadingImage != null) {
               this.loadingImage.Dispose(var1.gl);
               this.loadingImage = null;
            }
         } catch (Exception var7) {
            var10001 = false;
            break label135;
         }

         try {
            this.SortTable = null;
            this.ObjStock = null;
            this.controller = null;
         } catch (Exception var6) {
            var10001 = false;
         }
      }

      try {
         if (this.osb != null) {
            this.osb.Dispose(var1.gl);
            this.osb = null;
            this.osbOK = true;
         }
      } catch (Exception var5) {
      }

   }

   public void Draw(GlobalWork var1) {
      if (!bDrawSkip && !var1.bResume) {
         this.gl = var1.gl;
         if (this.osb != null) {
            // Migracao ES 1.0 -> ES 2.0: viewport/ortho do FBO e da tela agora
            // sao absorvidos por offscreen.bind()/bindClear() (recebem GlobalWork).
            this.osb.bind(this.gl, var1);
            Graphics2D.getInstance().clear(var1.gl);

            try {
               this.DrawExec(var1);
               Graphics2D.getInstance().flash(var1.gl);
            } catch (Exception var4) {
            }

            this.osb.bindClear(this.gl, var1);
            Graphics2D.getInstance().clear(var1.gl);
            this.osb.draw(this.gl, var1.iScreenDrawOffsetX - var1.iScreenOffsetX, var1.iScreenDrawOffsetY, var1.iScreenScalWidth, var1.iScreenScalHeight);
            Graphics2D.getInstance().flash(var1.gl);
         } else {
            Graphics2D.getInstance().clear(var1.gl);

            try {
               this.DrawExec(var1);
               Graphics2D.getInstance().flash(var1.gl);
            } catch (Exception var3) {
            }
         }
      } else {
         Graphics2D.getInstance().clear(var1.gl);
      }

   }

   public void DrawImage(GlobalWork var1, ObjReq var2, int var3, int var4, int var5, int var6, int var7, int var8, int var9, int var10, int var11, int var12) {
      var10 = var2.img * 9;
      int var20 = this.ChrGameData[var2.acttype].getData(0)[var10] & 255;
      int var17 = this.ChrGameData[var2.acttype].getImageWidth(var20);
      int var22 = this.ChrGameData[var2.acttype].getImageHeight(var20);
      if (var17 > 0 && var22 > 0) {
         short var18 = (short)((this.ChrGameData[var2.acttype].getData(0)[var10 + 1] & 255 & 255) << 8 | this.ChrGameData[var2.acttype].getData(0)[var10 + 2] & 255 & 255);
         int var19 = var2.iOffsetSprXPos;
         short var21 = (short)((this.ChrGameData[var2.acttype].getData(0)[var10 + 3] & 255 & 255) << 8 | this.ChrGameData[var2.acttype].getData(0)[var10 + 4] & 255 & 255);
         int var15 = var2.iOffsetSprYPos;
         int var16 = (short)((this.ChrGameData[var2.acttype].getData(0)[var10 + 5] & 255 & 255) << 8 | this.ChrGameData[var2.acttype].getData(0)[var10 + 6] & 255 & 255) + var2.iOffsetSprXSize;
         byte var14 = this.ChrGameData[var2.acttype].getData(0)[var10 + 7];
         int var23 = (short)(this.ChrGameData[var2.acttype].getData(0)[var10 + 8] & 255 & 255 | (var14 & 255 & 255) << 8) + var2.iOffsetSprYSize;
         float var13;
         if (var2.acttype != 3 && var2.acttype != 4) {
            var13 = 1.0F;
         } else {
            var13 = 2.0F;
         }

         int var24 = var2.iAlpha + var2.iGlobalAlpha;
         var10 = var24;
         if (var24 > 255) {
            var10 = 255;
         }

         var24 = var10;
         if (var10 < 0) {
            var24 = 0;
         }

         if (this.ChrGameData[var2.acttype].getImage(var20) != 0) {
            if (var24 == 0 && (var2.wActFlag & 2048) == 0) {
               Graphics2D.getInstance().drawMode(var1.gl, 3);
               Graphics2D.getInstance().setColorGl(var1.gl, 255, 255, 255, 255);
            } else if ((var2.wActFlag & 512) == 0 && (var2.wObjFlag & 512) == 0) {
               if ((var2.wActFlag & 1024) == 0 && (var2.wObjFlag & 1024) == 0) {
                  if (var24 == 255) {
                     Graphics2D.getInstance().drawMode(var1.gl, 3);
                  } else {
                     Graphics2D.getInstance().drawMode(var1.gl, 0);
                  }

                  Graphics2D.getInstance().setColorGl(var1.gl, 255, 255, 255, var24);
               } else {
                  Graphics2D.getInstance().setColorGl(var1.gl, 255, 255, 255, 255);
                  Graphics2D.getInstance().drawMode(var1.gl, 2);
               }
            } else {
               Graphics2D.getInstance().setColorGl(var1.gl, 255, 255, 255, var24);
               Graphics2D.getInstance().drawMode(var1.gl, 1);
            }

            byte var25 = 0;
            if ((var5 & 16) != 0) {
               var10 = var3 - var16 * var11 / 100;
               var3 = 1;
            } else {
               var10 = var3;
               var3 = var25;
            }

            if ((var5 & 32) != 0) {
               var4 -= var23 * var12 / 100;
               var3 |= 2;
            }

            Graphics2D.getInstance().drawTexture(var1.gl, this.ChrGameData[var2.acttype].getImage(var20), var10, var4, var8 + var6, var9 + var7, var16, var23, (float)(var18 + var19) * var13 / (float)var17, (float)(var21 + var15) * var13 / (float)var22, (float)var16 * var13 / (float)var17, (float)var23 * var13 / (float)var22, var3, var2.iRotate, (float)var11 / 100.0F, (float)var12 / 100.0F);
            bDrawPiece = true;
         }
      }

   }

   void DrawSprite(GlobalWork var1, ObjReq var2, int var3, int var4, int var5, int var6, int var7) {
      if (var2.iSpriteStatus[2] > 0) {
         var5 = var2.acttype & -1044481;
         byte[] var13;
         if (iBackXSize == 0 && (var2.wObjFlag & 2) != 0) {
            var13 = this.ChrGameData[var5].getData(0);
            var7 = var2.img;
            byte var15 = var13[(var7 << 1) + 5];
            iBackXSize = (var13[((short)(var13[(var7 << 1) + 4] & 255 & 255 | (var15 & 255 & 255) << 8) << 2) + 4 + ((short)((var13[1] & 255 & 255) << 8 | var13[0] & 255 & 255) << 1) + 4] & 255) << 5;
         }

         SpriteData var14 = this.ChrGameData[var5].getSprite();
         if (var14 != null) {
            int var8;
            label54: {
               var13 = var14.getData();
               var7 = 0;
               var6 = 0;
               if ((var2.wObjFlag & 2) != 0) {
                  var6 = var1.iScreenDrawOffsetX - var1.iScreenOffsetX - 632;
                  var8 = var1.iScreenScalWidth;
                  var5 = var6;
                  if (var2.Work[3] > 0) {
                     var5 = var6;
                     if (var2.Work[3] != 100) {
                        var5 = var6 * var2.Work[3];
                     }
                  }

                  var6 = var8;
                  var7 = var5;
                  if (var3 > -300) {
                     var3 -= iBackXSize;
                     var6 = var5;
                     var7 = var8;
                     var5 = var3;
                     break label54;
                  }
               }

               var5 = var6;
               var6 = var7;
               var7 = var5;
            }

            for(var5 = var3; var5 < var1.iScreenScalWidth; var5 += iBackXSize) {
               if ((var2.wObjFlag & 2) == 0 || var5 >= var6 && var5 <= var7) {
                  var3 = var2.iSpriteStatus[20];

                  for(var8 = 0; var8 < var2.iSpriteStatus[3]; ++var8) {
                     int var9 = var13[var3 + 34] & 255;
                     if (var9 == 0) {
                        var3 += var2.iSpriteStatus[21];
                     } else if ((short)(var13[var3] & 255 | (var13[var3 + 1] & 255) << 8) < 0) {
                        var3 += var2.iSpriteStatus[21];
                     } else {
                        int var11 = var14.getImage((short)(var13[var3] & 255 | (var13[var3 + 1] & 255) << 8));
                        int var12 = var14.getImageWidth((short)(var13[var3] & 255 | (var13[var3 + 1] & 255) << 8));
                        int var10 = var14.getImageHeight((short)(var13[var3] & 255 | (var13[var3 + 1] & 255) << 8));
                        if (var11 != 0 && var12 > 0 && var10 > 0) {
                           Graphics2D.getInstance().setColorGl(var1.gl, 255, 255, 255, var9);
                           switch(var13[var3 + 35] & 255) {
                           case 0:
                              if (var9 != 255) {
                                 Graphics2D.getInstance().drawMode(var1.gl, 0);
                              } else {
                                 Graphics2D.getInstance().drawMode(var1.gl, 3);
                              }
                              break;
                           case 1:
                              Graphics2D.getInstance().drawMode(var1.gl, 1);
                              break;
                           case 2:
                              Graphics2D.getInstance().drawMode(var1.gl, 2);
                           }

                           __vertex[0] = (short)(var13[var3 + 2] & 255 | (var13[var3 + 2 + 1] & 255) << 8);
                           __vertex[1] = (short)(var13[var3 + 4] & 255 | (var13[var3 + 4 + 1] & 255) << 8);
                           __vertex[2] = (short)(var13[var3 + 6] & 255 | (var13[var3 + 6 + 1] & 255) << 8);
                           __vertex[3] = (short)(var13[var3 + 8] & 255 | (var13[var3 + 8 + 1] & 255) << 8);
                           __vertex[4] = (short)(var13[var3 + 10] & 255 | (var13[var3 + 10 + 1] & 255) << 8);
                           __vertex[5] = (short)(var13[var3 + 12] & 255 | (var13[var3 + 12 + 1] & 255) << 8);
                           __vertex[8] = (short)(var13[var3 + 14] & 255 | (var13[var3 + 14 + 1] & 255) << 8);
                           __vertex[9] = (short)(var13[var3 + 16] & 255 | (var13[var3 + 16 + 1] & 255) << 8);
                           __coord[0] = (float)((short)(var13[var3 + 18] & 255 | (var13[var3 + 18 + 1] & 255) << 8)) / (float)var12;
                           __coord[1] = (float)((short)(var13[var3 + 20] & 255 | (var13[var3 + 20 + 1] & 255) << 8)) / (float)var10;
                           __coord[2] = (float)((short)(var13[var3 + 22] & 255 | (var13[var3 + 22 + 1] & 255) << 8)) / (float)var12;
                           __coord[3] = (float)((short)(var13[var3 + 24] & 255 | (var13[var3 + 24 + 1] & 255) << 8)) / (float)var10;
                           __coord[4] = (float)((short)(var13[var3 + 26] & 255 | (var13[var3 + 26 + 1] & 255) << 8)) / (float)var12;
                           __coord[5] = (float)((short)(var13[var3 + 28] & 255 | (var13[var3 + 28 + 1] & 255) << 8)) / (float)var10;
                           __coord[6] = __coord[0];
                           __coord[7] = __coord[1];
                           __coord[8] = (float)((short)(var13[var3 + 30] & 255 | (var13[var3 + 30 + 1] & 255) << 8)) / (float)var12;
                           __coord[9] = (float)((short)(var13[var3 + 32] & 255 | (var13[var3 + 32 + 1] & 255) << 8)) / (float)var10;
                           __coord[10] = __coord[4];
                           __coord[11] = __coord[5];
                           __vertex[0] += var5;
                           __vertex[1] = -(__vertex[1] + var4);
                           __vertex[2] += var5;
                           __vertex[3] = -(__vertex[3] + var4);
                           __vertex[4] += var5;
                           __vertex[5] = -(__vertex[5] + var4);
                           __vertex[8] += var5;
                           __vertex[9] = -(__vertex[9] + var4);
                           Graphics2D.getInstance().drawTexture(var1.gl, var11, __vertex, __coord);
                           var3 += var2.iSpriteStatus[21];
                        } else {
                           var3 += var2.iSpriteStatus[21];
                        }
                     }
                  }

                  if ((var2.wObjFlag & 2) == 0) {
                     break;
                  }
               }
            }
         }
      }

   }

   public void DrawText(GlobalWork var1, int var2, int var3, int var4, String var5, int var6, int var7, int var8, int var9, int var10, int var11, int var12) {
      RectF var14 = this.stringTexture[var2].drawString(var5, var8, var9, var10, var11, 255);
      if (var14 != null) {
         iStringXpos = (int)var14.left + (int)var14.width();
         TCB var13 = this._TaskMake(var1, 34, var3);
         var13._work[0] = var4;
         var13._work[1] = var6;
         var13._work[2] = var7;
         var13._work[3] = (int)var14.left;
         var13._work[4] = (int)var14.top;
         var13._work[5] = (int)var14.width();
         var13._work[6] = (int)var14.height();
         var13._work[7] = var12;
         var13._work[8] = var2;
      }

   }

   public void DrawTextClear(GlobalWork var1, int var2) {
      this.stringTexture[var2].clear();
   }

   int EventDamage(GlobalWork var1, int var2, int var3, int var4) {
      var4 = AttackMul[var3] * (short)(this.ChrGameData[var3 + 3].piGameData[this.ChrGameData[var3 + 3].piGameDataPos[35] + (var2 << 1) * this.ChrGameData[var3 + 3].piGameDataXSize[35] + 1] << 8 & '\uff00' | this.ChrGameData[var3 + 3].piGameData[this.ChrGameData[var3 + 3].piGameDataPos[35] + (var2 << 1) * this.ChrGameData[var3 + 3].piGameDataXSize[35]]) / 100 * (100 - DeffenceMul[var4]) / 100;
      var2 = var4;
      if (AngryOn[var3]) {
         short[] var5 = this.ChrGameData[var3 + 3].piGameData;
         var2 = this.ChrGameData[var3 + 3].piGameDataPos[37];
         var3 = this.ChrGameData[var3 + 3].piGameDataXSize[37];
         var2 = var4 * var5[var2 + 0] / 100;
      }

      return var2;
   }

   boolean ExtremeCheck(GlobalWork var1, int var2, int var3) {
      boolean var5 = true;
      boolean var4;
      if (var2 == 0) {
         if (Synchro[var3] >= 100) {
            var4 = var5;
            if (tcbPlayer[var3].obj.ano == 1) {
               return var4;
            }

            var4 = var5;
            if (tcbPlayer[var3].obj.ano == 2) {
               return var4;
            }

            var4 = var5;
            if (tcbPlayer[var3].obj.ano == 3) {
               return var4;
            }

            var4 = var5;
            if (tcbPlayer[var3].obj.ano == 5) {
               return var4;
            }

            var4 = var5;
            if (tcbPlayer[var3].obj.ano == 6) {
               return var4;
            }

            var4 = var5;
            if (tcbPlayer[var3].obj.ano == 7) {
               return var4;
            }

            var4 = var5;
            if (tcbPlayer[var3].obj.ano == 8) {
               return var4;
            }

            var4 = var5;
            if (tcbPlayer[var3].obj.ano == 9) {
               return var4;
            }

            var4 = var5;
            if (tcbPlayer[var3].obj.ano == 10) {
               return var4;
            }

            var4 = var5;
            if (tcbPlayer[var3].obj.ano == 11) {
               return var4;
            }

            var4 = var5;
            if (tcbPlayer[var3].obj.ano == 12) {
               return var4;
            }

            if (tcbPlayer[var3].obj.ano == 0) {
               var4 = var5;
               return var4;
            }
         }
      } else if (Synchro[var3] >= 200) {
         var4 = var5;
         if (tcbPlayer[var3].obj.ano == 1) {
            return var4;
         }

         var4 = var5;
         if (tcbPlayer[var3].obj.ano == 2) {
            return var4;
         }

         var4 = var5;
         if (tcbPlayer[var3].obj.ano == 3) {
            return var4;
         }

         var4 = var5;
         if (tcbPlayer[var3].obj.ano == 5) {
            return var4;
         }

         var4 = var5;
         if (tcbPlayer[var3].obj.ano == 6) {
            return var4;
         }

         var4 = var5;
         if (tcbPlayer[var3].obj.ano == 7) {
            return var4;
         }

         var4 = var5;
         if (tcbPlayer[var3].obj.ano == 8) {
            return var4;
         }

         var4 = var5;
         if (tcbPlayer[var3].obj.ano == 9) {
            return var4;
         }

         var4 = var5;
         if (tcbPlayer[var3].obj.ano == 10) {
            return var4;
         }

         var4 = var5;
         if (tcbPlayer[var3].obj.ano == 11) {
            return var4;
         }

         var4 = var5;
         if (tcbPlayer[var3].obj.ano == 12) {
            return var4;
         }

         var4 = var5;
         if (tcbPlayer[var3].obj.ano == 0) {
            return var4;
         }
      }

      var4 = false;
      return var4;
   }

   public boolean FILEInit(GlobalWork var1) {
      this._FILELoad(var1);
      return true;
   }

   void GDTString(GlobalWork var1, int var2, int var3, int var4, int var5, int var6, int var7, int var8, int var9) {
      this.SetString(var1, 0, 0, var2, 0, var3, var4, var5, var6, var7, var8, var9, 0);
   }

   /*public void Game(GlobalWork var1, int var2) {
      MD = var2;
      if (var2 >= 675 && var2 <= 730) {
         this.Game1(var1, var2);
      } else if (var2 >= 731 && var2 <= 795) {
         this.Game2(var1, var2);
      } else if (var2 > 0 && var2 <= 24) {
         this.Game17(var1, var2);
      } else if (var2 >= 25 && var2 <= 42) {
         this.Game8(var1, var2);
      } else if (var2 >= 796 && var2 <= 844) {
         this.Game4(var1, var2);
      } else if (var2 >= 862 && var2 <= 895) {
         this.Game5(var1, var2);
      } else if (var2 >= 896 && var2 <= 942) {
         this.Game6(var1, var2);
      } else if (var2 >= 943 && var2 <= 997) {
         this.Game7(var1, var2);
      } else if (var2 >= 998 && var2 <= 1080) {
         this.Game3(var1, var2);
      } else if (var2 >= 1081 && var2 <= 1122) {
         this.Game16(var1, var2);
      } else if (var2 >= 43 && var2 <= 121) {
         this.Game9(var1, var2);
      } else if (var2 >= 427 && var2 <= 628) {
         this.Game10(var1, var2);
      } else if (var2 >= 845 && var2 <= 861) {
         this.Game11(var1, var2);
      } else if (var2 >= 184 && var2 <= 292) {
         this.Game12(var1, var2);
      } else if (var2 >= 122 && var2 <= 183) {
         this.Game13(var1, var2);
      } else if (var2 >= 293 && var2 <= 426) {
         this.Game14(var1, var2);
      } else if (var2 >= 629 && var2 <= 674) {
         this.Game15(var1, var2);
      }

   }*/

   public void Game13(GlobalWork var1, int var2) {
   }

   void GdtBGM(GlobalWork var1, int var2) {
      int var3 = this.pGameData.piGameData[this.pGameData.piGameDataPos[161] + this.pGameData.piGameDataXSize[161] * var2] - 1;
      if (iPlayBGMNo != var3) {
         if (this.pGameData.piGameData[this.pGameData.piGameDataPos[161] + this.pGameData.piGameDataXSize[161] * var2 + 1] == 0) {
            iPlayBGMNo = var3;
            bBGMPlayLoop = false;
            this.PlayBGM(var1, iPlayBGMNo, bBGMPlayLoop);
         } else {
            iPlayBGMNo = var3;
            bBGMPlayLoop = true;
            this.PlayBGM(var1, iPlayBGMNo, bBGMPlayLoop);
         }
      }

   }

   public int GetAppFree(GlobalWork var1) {
      return ConfigData[12534];
   }

   public int GetAtanTable(int var1, int var2) {
      byte var5 = 0;
      if (var1 == 0) {
         if (var2 > 0) {
            var2 = 128;
         } else {
            var2 = 384;
         }
      } else if (var2 == 0) {
         var2 = var5;
         if (var1 <= 0) {
            var2 = 256;
         }
      } else {
         float var3;
         float var4;
         if (var1 > 0) {
            var3 = (float)(var1 >> 16);
            var4 = (float)(var2 >> 16);
            if (var2 < 0) {
               var4 = -var4;
               if (var4 <= var3) {
                  var2 = 512 - this.AtanTable[(int)(var4 * 512.0F / var3)] & 511;
               } else {
                  short var8;
                  try {
                     var8 = this.AtanTable[(int)(var3 * 512.0F / var4)];
                  } catch (Exception var7) {
                     var2 = var5;
                     return var2;
                  }

                  var2 = var8 + 384;
               }
            } else if (var4 > var3) {
               var2 = 128 - this.AtanTable[(int)(var3 * 512.0F / var4)];
            } else {
               var2 = this.AtanTable[(int)(var4 * 512.0F / var3)];
            }
         } else {
            var4 = (float)(var2 >> 16);
            var3 = -((float)(var1 >> 16));
            if (var2 <= 0) {
               var4 = -var4;
               if (var4 > var3) {
                  var2 = 384 - this.AtanTable[(int)(var3 * 512.0F / var4)];
               } else {
                  var2 = this.AtanTable[(int)(var4 * 512.0F / var3)] + 256;
               }
            } else if (var4 > var3) {
               var2 = this.AtanTable[(int)(var3 * 512.0F / var4)] + 128;
            } else {
               var2 = 256 - this.AtanTable[(int)(var4 * 512.0F / var3)];
            }
         }
      }

      return var2;
   }

   public int GetAttack(GlobalWork var1, int var2) {
      byte var4 = 98;
      int var3 = Level[var2] + AddLevel[var2];
      short[] var7 = this.ChrGameData[var2 + 3].piGameData;
      int var5 = this.ChrGameData[var2 + 3].piGameDataPos[3];
      int var6 = this.ChrGameData[var2 + 3].piGameDataXSize[3];
      var5 = var7[var5 + 0 + 12];
      if (var3 >= 98) {
         var3 = var4;
      }

      for(int var8 = 0; var8 <= var3; ++var8) {
         var5 += this.ChrGameData[var2 + 3].piGameData[this.ChrGameData[var2 + 3].piGameDataPos[7] + this.ChrGameData[var2 + 3].piGameDataXSize[7] * var8 + 1];
      }

      return var5;
   }

   public int GetAttackEvent(GlobalWork var1, int var2) {
      byte var6 = 98;
      int var5 = Level[var2] + AddLevel[var2];
      short[] var8 = this.ChrGameData[var2 + 3].piGameData;
      int var4 = this.ChrGameData[var2 + 3].piGameDataPos[3];
      int var3 = this.ChrGameData[var2 + 3].piGameDataXSize[3];
      var4 = var8[var4 + 0 + 12] * 10;
      var8 = this.ChrGameData[var2 + 3].piGameData;
      var3 = this.ChrGameData[var2 + 3].piGameDataPos[3];
      int var7 = this.ChrGameData[var2 + 3].piGameDataXSize[3];
      var3 = var8[var3 + 0 + 14] * 10;
      if (var3 <= 0) {
         var3 = 1000;
      }

      if (var4 <= 0) {
         var4 = 1000;
      }

      if (var5 >= 98) {
         var5 = var6;
      }

      var7 = 0;

      for(int var9 = 0; var9 <= var5; ++var9) {
         var7 += this.ChrGameData[var2 + 3].piGameData[this.ChrGameData[var2 + 3].piGameDataPos[7] + this.ChrGameData[var2 + 3].piGameDataXSize[7] * var9 + 1];
      }

      var4 = var3 + var4 + var7 * 1000;
      var3 = var4;
      if (AngryOn[var2]) {
         var8 = this.ChrGameData[var2 + 3].piGameData;
         var3 = this.ChrGameData[var2 + 3].piGameDataPos[37];
         var2 = this.ChrGameData[var2 + 3].piGameDataXSize[37];
         var3 = var4 * var8[var3 + 0] / 100;
      }

      return var3;
   }

   public int GetAttackSelect(GlobalWork var1, int var2) {
      int var4 = Level[var2] + AddLevel[var2];
      short[] var6 = this.ChrGameData[var2 + 3].piGameData;
      int var3 = this.ChrGameData[var2 + 3].piGameDataPos[3];
      int var5 = this.ChrGameData[var2 + 3].piGameDataXSize[3];
      short var7 = var6[var3 + 0 + 12];
      var3 = var4;
      if (var4 >= 98) {
         var3 = 98;
      }

      var4 = 0;

      for(var5 = var7 * 10; var4 <= var3; ++var4) {
         var5 += this.ChrGameData[var2 + 3].piGameData[this.ChrGameData[var2 + 3].piGameDataPos[7] + this.ChrGameData[var2 + 3].piGameDataXSize[7] * var4 + 1] * 1000;
      }

      return var5;
   }

   int GetBOSS(GlobalWork var1, int var2) {
      byte var5 = 0;
      int var3 = 0;

      int var4;
      while(true) {
         var4 = var5;
         if (var3 >= this.ChrGameData[var2 + 3].piGameDataXSize[40]) {
            break;
         }

         var4 = this.ChrGameData[var2 + 3].piGameData[this.ChrGameData[var2 + 3].piGameDataPos[40] + this.ChrGameData[var2 + 3].piGameDataXSize[40] + var3] - 1;
         if (ConfigData[var4 * 100 + 30 + 1] != 0 && this.CheckCharctorFiles(var1, var4)) {
            break;
         }

         ++var3;
      }

      return var4;
   }

   int GetBall(GlobalWork var1, int var2) {
      var2 = (var2 << 1) + 12445;
      byte var3 = ConfigData[var2];
      return (ConfigData[var2 + 1] & 255) << 8 | var3 & 255;
   }

   int GetBallLine(GlobalWork var1) {
      return ConfigData[12443] & 255 | (ConfigData[12444] & 255) << 8;
   }

   int GetBuyPack(GlobalWork var1, int var2) {
      byte var3 = 1;
      byte var4;
      if (var2 >= 0 && (ConfigData[var2 / 8 + 12535] & 1 << var2 % 8) != 0) {
         var4 = var3;
      } else {
         var4 = 0;
      }

      return var4;
   }

   int GetCPU(GlobalWork var1, int var2) {
      int var3;
      if (this.isMission(var1) == 0) {
         iStageMax = 8;
         var3 = this.ChrGameData[var2 + 3].piGameData[this.ChrGameData[var2 + 3].piGameDataPos[40] + this.ChrGameData[var2 + 3].piGameDataXSize[40] * 3 + iStage] - 1;
         ++iStageCPU;
         if (this.CheckCharctorFiles(var1, var3)) {
            var2 = var3;
            return var2;
         }
      }

      var3 = iStageCPU;
      int var4 = this.GetBOSS(var1, var2);

      while(true) {
         if (var3 >= this.ChrGameData[var2 + 3].piGameDataXSize[40]) {
            var2 = -1;
            break;
         }

         short[] var7 = this.ChrGameData[var2 + 3].piGameData;
         int var5 = this.ChrGameData[var2 + 3].piGameDataPos[40];
         int var6 = this.ChrGameData[var2 + 3].piGameDataXSize[40];
         short var8 = var7[var5 + 0 + iStageCPU];
         ++iStageCPU;
         if (iDifficulty == 0 && iStage == 6 || var8 == 0) {
            iStageMax = iStage;
            var2 = var4;
            break;
         }

         var5 = var8 - 1;
         if (ConfigData[var5 * 100 + 30 + 1] != 0 && this.CheckCharctorFiles(var1, var5) && var4 != var5) {
            var2 = var5;
            break;
         }

         ++var3;
      }

      return var2;
   }

   public int GetCardAddAtack(GlobalWork var1, int var2) {
      byte var5 = 0;
      int var4;
      if (this.isMission(var1) == 0 && iPlayMode != 8) {
         var4 = var5;
      } else {
         short[] var9 = this.ChrGameData[var2 + 3].piGameData;
         var4 = this.ChrGameData[var2 + 3].piGameDataPos[3];
         int var3 = this.ChrGameData[var2 + 3].piGameDataXSize[3];
         short var7 = var9[var4 + 0 + 9];
         var9 = this.pGameData.piGameData;
         var4 = this.pGameData.piGameDataPos[155];
         var3 = this.pGameData.piGameDataXSize[155];
         short var8 = var9[var4 + 0];
         var4 = 0;

         for(var3 = 0; var4 < PlayerCardCount[var2]; ++var4) {
            int var6 = var3 + (short)((this.pGameData.piGameData[this.pGameData.piGameDataPos[PlayerCard[var2][var4] + 170] + this.pGameData.piGameDataXSize[PlayerCard[var2][var4] + 170] * 50 + (PlayerCardLevel[var2][var4] << 1) + 1] & 255) << 8 | this.pGameData.piGameData[this.pGameData.piGameDataPos[PlayerCard[var2][var4] + 170] + this.pGameData.piGameDataXSize[PlayerCard[var2][var4] + 170] * 50 + (PlayerCardLevel[var2][var4] << 1)] & 255) + (short)((this.pGameData.piGameData[this.pGameData.piGameDataPos[PlayerCard[var2][var4] + 170] + this.pGameData.piGameDataXSize[PlayerCard[var2][var4] + 170] * 6 + (PlayerCardLevel[var2][var4] << 1) + 1] & 255) << 8 | this.pGameData.piGameData[this.pGameData.piGameDataPos[PlayerCard[var2][var4] + 170] + this.pGameData.piGameDataXSize[PlayerCard[var2][var4] + 170] * 6 + (PlayerCardLevel[var2][var4] << 1)] & 255) * 1000;
            var3 = var6;
            if (var7 == (short)((this.pGameData.piGameData[this.pGameData.piGameDataPos[PlayerCard[var2][var4] + 170] + this.pGameData.piGameDataXSize[PlayerCard[var2][var4] + 170] * 44 + (PlayerCardLevel[var2][var4] << 1) + 1] & 255) << 8 | this.pGameData.piGameData[this.pGameData.piGameDataPos[PlayerCard[var2][var4] + 170] + this.pGameData.piGameDataXSize[PlayerCard[var2][var4] + 170] * 44 + (PlayerCardLevel[var2][var4] << 1)] & 255)) {
               var3 = var6 + var8;
            }
         }

         for(var4 = 0; var4 < PlayerCardFormationCount[var2]; ++var4) {
            var3 += this.GetCardAttackFm(var1, var2, var4);
         }

         var2 = this.pGameData.piGameDataYSize[149] - 1;

         while(true) {
            var4 = var5;
            if (var2 < 0) {
               break;
            }

            if (var3 >= this.pGameData.piGameData[this.pGameData.piGameDataPos[149] + this.pGameData.piGameDataXSize[149] * var2] * 1000) {
               var4 = var2;
               break;
            }

            --var2;
         }
      }

      return var4;
   }

   public int GetCardAngry(GlobalWork var1, int var2) {
      byte var7 = 0;
      int var6 = 0;
      int var3 = 0;

      while(true) {
         int var4 = var7;
         int var5 = var3;
         if (var6 >= PlayerCardCount[var2]) {
            while(var4 < PlayerCardFormationCount[var2]) {
               short var9 = this.pGameData.piGameData[this.pGameData.piGameDataPos[50] + PlayerCardFormation[var2][var4] * this.pGameData.piGameDataXSize[50]];
               short[] var8 = this.pGameData.piGameData;
               var3 = this.pGameData.piGameDataPos[var9];
               var5 += var8[(this.pGameData.piGameDataXSize[var9] << 4) + var3];
               ++var4;
            }

            return var5;
         }

         var3 += (short)((this.pGameData.piGameData[this.pGameData.piGameDataPos[PlayerCard[var2][var6] + 170] + (this.pGameData.piGameDataXSize[PlayerCard[var2][var6] + 170] << 5) + (PlayerCardLevel[var2][var6] << 1) + 1] & 255) << 8 | this.pGameData.piGameData[this.pGameData.piGameDataPos[PlayerCard[var2][var6] + 170] + (this.pGameData.piGameDataXSize[PlayerCard[var2][var6] + 170] << 5) + (PlayerCardLevel[var2][var6] << 1)] & 255);
         ++var6;
      }
   }

   public int GetCardAttack(GlobalWork var1, int var2) {
      byte var8 = 0;
      short[] var11 = this.ChrGameData[var2 + 3].piGameData;
      int var3 = this.ChrGameData[var2 + 3].piGameDataPos[3];
      int var4 = this.ChrGameData[var2 + 3].piGameDataXSize[3];
      short var9 = var11[var3 + 0 + 9];
      var11 = this.pGameData.piGameData;
      var3 = this.pGameData.piGameDataPos[155];
      var4 = this.pGameData.piGameDataXSize[155];
      short var10 = var11[var3 + 0];
      int var5 = 0;
      var4 = 0;
      var3 = 0;

      while(true) {
         int var6 = var8;
         int var7 = var3;
         if (var5 >= PlayerCardCount[var2]) {
            while(var6 < PlayerCardFormationCount[var2]) {
               short var12 = this.pGameData.piGameData[this.pGameData.piGameDataPos[50] + PlayerCardFormation[var2][var6] * this.pGameData.piGameDataXSize[50]];
               var11 = this.pGameData.piGameData;
               var5 = this.pGameData.piGameDataPos[var12];
               var7 += var11[this.pGameData.piGameDataXSize[var12] * 3 + var5];
               ++var6;
            }

            var3 = var4 / 1000 + var7;
            var2 = var3;
            if (var3 == 0) {
               var2 = 1;
            }

            return var2;
         }

         var4 += (short)((this.pGameData.piGameData[this.pGameData.piGameDataPos[PlayerCard[var2][var5] + 170] + this.pGameData.piGameDataXSize[PlayerCard[var2][var5] + 170] * 50 + (PlayerCardLevel[var2][var5] << 1) + 1] & 255) << 8 | this.pGameData.piGameData[this.pGameData.piGameDataPos[PlayerCard[var2][var5] + 170] + this.pGameData.piGameDataXSize[PlayerCard[var2][var5] + 170] * 50 + (PlayerCardLevel[var2][var5] << 1)] & 255);
         var6 = var3 + (short)((this.pGameData.piGameData[this.pGameData.piGameDataPos[PlayerCard[var2][var5] + 170] + this.pGameData.piGameDataXSize[PlayerCard[var2][var5] + 170] * 6 + (PlayerCardLevel[var2][var5] << 1) + 1] & 255) << 8 | this.pGameData.piGameData[this.pGameData.piGameDataPos[PlayerCard[var2][var5] + 170] + this.pGameData.piGameDataXSize[PlayerCard[var2][var5] + 170] * 6 + (PlayerCardLevel[var2][var5] << 1)] & 255);
         var3 = var4;
         if (var9 == (short)((this.pGameData.piGameData[this.pGameData.piGameDataPos[PlayerCard[var2][var5] + 170] + this.pGameData.piGameDataXSize[PlayerCard[var2][var5] + 170] * 44 + (PlayerCardLevel[var2][var5] << 1) + 1] & 255) << 8 | this.pGameData.piGameData[this.pGameData.piGameDataPos[PlayerCard[var2][var5] + 170] + this.pGameData.piGameDataXSize[PlayerCard[var2][var5] + 170] * 44 + (PlayerCardLevel[var2][var5] << 1)] & 255)) {
            var3 = var4 + var10;
         }

         ++var5;
         var4 = var3;
         var3 = var6;
      }
   }

   public int GetCardAttackFm(GlobalWork var1, int var2, int var3) {
      if (PlayerCardFormationCount[var2] > var3 && PlayerCardFormation[var2][var3] != 0) {
         short var5 = this.pGameData.piGameData[this.pGameData.piGameDataPos[50] + PlayerCardFormation[var2][var3] * this.pGameData.piGameDataXSize[50]];
         short[] var4 = this.pGameData.piGameData;
         var2 = this.pGameData.piGameDataPos[var5];
         var2 = var4[this.pGameData.piGameDataXSize[var5] * 3 + var2] * 1000;
      } else {
         var2 = 0;
      }

      return var2;
   }

   public int GetCardAttackFmALL(GlobalWork var1, int var2) {
      int var4 = 0;

      for(int var3 = 0; var3 < PlayerCardFormationCount[var2]; ++var3) {
         short var5 = this.pGameData.piGameData[this.pGameData.piGameDataPos[50] + PlayerCardFormation[var2][var3] * this.pGameData.piGameDataXSize[50]];
         short[] var7 = this.pGameData.piGameData;
         int var6 = this.pGameData.piGameDataPos[var5];
         var4 += var7[this.pGameData.piGameDataXSize[var5] * 3 + var6] * 1000;
      }

      return var4;
   }

   public int GetCardBattlePoint(GlobalWork var1, int var2, int var3) {
      short[] var10 = this.ChrGameData[var2 + 3].piGameData;
      int var4 = this.ChrGameData[var2 + 3].piGameDataPos[3];
      int var5 = this.ChrGameData[var2 + 3].piGameDataXSize[3];
      short var6 = var10[var4 + 0 + 9];
      var10 = this.pGameData.piGameData;
      var5 = this.pGameData.piGameDataPos[155];
      var4 = this.pGameData.piGameDataXSize[155];
      short var9 = var10[var5 + 0];
      if (PlayerCardCount[var2] <= var3) {
         var2 = 0;
      } else {
         var5 = (short)((this.pGameData.piGameData[this.pGameData.piGameDataPos[PlayerCard[var2][var3] + 170] + this.pGameData.piGameDataXSize[PlayerCard[var2][var3] + 170] * 50 + (PlayerCardLevel[var2][var3] << 1) + 1] & 255) << 8 | this.pGameData.piGameData[this.pGameData.piGameDataPos[PlayerCard[var2][var3] + 170] + this.pGameData.piGameDataXSize[PlayerCard[var2][var3] + 170] * 50 + (PlayerCardLevel[var2][var3] << 1)] & 255) + 0 + (short)((this.pGameData.piGameData[this.pGameData.piGameDataPos[PlayerCard[var2][var3] + 170] + this.pGameData.piGameDataXSize[PlayerCard[var2][var3] + 170] * 52 + (PlayerCardLevel[var2][var3] << 1) + 1] & 255) << 8 | this.pGameData.piGameData[this.pGameData.piGameDataPos[PlayerCard[var2][var3] + 170] + this.pGameData.piGameDataXSize[PlayerCard[var2][var3] + 170] * 52 + (PlayerCardLevel[var2][var3] << 1)] & 255);
         short var7 = (short)((this.pGameData.piGameData[this.pGameData.piGameDataPos[PlayerCard[var2][var3] + 170] + this.pGameData.piGameDataXSize[PlayerCard[var2][var3] + 170] * 6 + (PlayerCardLevel[var2][var3] << 1) + 1] & 255) << 8 | this.pGameData.piGameData[this.pGameData.piGameDataPos[PlayerCard[var2][var3] + 170] + this.pGameData.piGameDataXSize[PlayerCard[var2][var3] + 170] * 6 + (PlayerCardLevel[var2][var3] << 1)] & 255);
         short var8 = (short)((this.pGameData.piGameData[this.pGameData.piGameDataPos[PlayerCard[var2][var3] + 170] + this.pGameData.piGameDataXSize[PlayerCard[var2][var3] + 170] * 12 + (PlayerCardLevel[var2][var3] << 1) + 1] & 255) << 8 | this.pGameData.piGameData[this.pGameData.piGameDataPos[PlayerCard[var2][var3] + 170] + this.pGameData.piGameDataXSize[PlayerCard[var2][var3] + 170] * 12 + (PlayerCardLevel[var2][var3] << 1)] & 255);
         var4 = var5;
         if (var6 == (short)((this.pGameData.piGameData[this.pGameData.piGameDataPos[PlayerCard[var2][var3] + 170] + this.pGameData.piGameDataXSize[PlayerCard[var2][var3] + 170] * 44 + (PlayerCardLevel[var2][var3] << 1) + 1] & 255) << 8 | this.pGameData.piGameData[this.pGameData.piGameDataPos[PlayerCard[var2][var3] + 170] + this.pGameData.piGameDataXSize[PlayerCard[var2][var3] + 170] * 44 + (PlayerCardLevel[var2][var3] << 1)] & 255)) {
            var4 = var5 + (var9 << 1);
         }

         var3 = var4 + (var7 + 0 + var8) * 1000;
         var2 = var3;
         if (var3 < 1000) {
            var2 = 1000;
         }
      }

      return var2;
   }

   public int GetCardBattlePointFm(GlobalWork var1, int var2, int var3) {
      return this.GetCardAttackFm(var1, var2, var3) + this.GetCardDefenceFm(var1, var2, var3);
   }

   public int GetCardDefenceFm(GlobalWork var1, int var2, int var3) {
      if (PlayerCardFormationCount[var2] > var3 && PlayerCardFormation[var2][var3] != 0) {
         short var5 = this.pGameData.piGameData[this.pGameData.piGameDataPos[50] + PlayerCardFormation[var2][var3] * this.pGameData.piGameDataXSize[50]];
         short[] var4 = this.pGameData.piGameData;
         var3 = this.pGameData.piGameDataPos[var5];
         var2 = var4[this.pGameData.piGameDataXSize[var5] * 6 + var3] * 1000;
      } else {
         var2 = 0;
      }

      return var2;
   }

   public int GetCardDefenceFmALL(GlobalWork var1, int var2) {
      int var4 = 0;

      for(int var3 = 0; var3 < PlayerCardFormationCount[var2]; ++var3) {
         short var5 = this.pGameData.piGameData[this.pGameData.piGameDataPos[50] + PlayerCardFormation[var2][var3] * this.pGameData.piGameDataXSize[50]];
         short[] var7 = this.pGameData.piGameData;
         int var6 = this.pGameData.piGameDataPos[var5];
         var4 += var7[this.pGameData.piGameDataXSize[var5] * 6 + var6] * 1000;
      }

      return var4;
   }

   public int GetCardDeffence(GlobalWork var1, int var2) {
      byte var8 = 0;
      short[] var11 = this.ChrGameData[var2 + 3].piGameData;
      int var4 = this.ChrGameData[var2 + 3].piGameDataPos[3];
      int var3 = this.ChrGameData[var2 + 3].piGameDataXSize[3];
      short var9 = var11[var4 + 0 + 9];
      var11 = this.pGameData.piGameData;
      var3 = this.pGameData.piGameDataPos[155];
      var4 = this.pGameData.piGameDataXSize[155];
      short var10 = var11[var3 + 0];
      int var5 = 0;
      var4 = 0;
      var3 = 0;

      while(true) {
         int var6 = var8;
         int var7 = var3;
         if (var5 >= PlayerCardCount[var2]) {
            while(var6 < PlayerCardFormationCount[var2]) {
               short var12 = this.pGameData.piGameData[this.pGameData.piGameDataPos[50] + PlayerCardFormation[var2][var6] * this.pGameData.piGameDataXSize[50]];
               var11 = this.pGameData.piGameData;
               var3 = this.pGameData.piGameDataPos[var12];
               var7 += var11[this.pGameData.piGameDataXSize[var12] * 6 + var3];
               ++var6;
            }

            var3 = var4 / 1000 + var7;
            var2 = var3;
            if (var3 == 0) {
               var2 = 1;
            }

            return var2;
         }

         var4 += (short)((this.pGameData.piGameData[this.pGameData.piGameDataPos[PlayerCard[var2][var5] + 170] + this.pGameData.piGameDataXSize[PlayerCard[var2][var5] + 170] * 52 + (PlayerCardLevel[var2][var5] << 1) + 1] & 255) << 8 | this.pGameData.piGameData[this.pGameData.piGameDataPos[PlayerCard[var2][var5] + 170] + this.pGameData.piGameDataXSize[PlayerCard[var2][var5] + 170] * 52 + (PlayerCardLevel[var2][var5] << 1)] & 255);
         var6 = var3 + (short)((this.pGameData.piGameData[this.pGameData.piGameDataPos[PlayerCard[var2][var5] + 170] + this.pGameData.piGameDataXSize[PlayerCard[var2][var5] + 170] * 12 + (PlayerCardLevel[var2][var5] << 1) + 1] & 255) << 8 | this.pGameData.piGameData[this.pGameData.piGameDataPos[PlayerCard[var2][var5] + 170] + this.pGameData.piGameDataXSize[PlayerCard[var2][var5] + 170] * 12 + (PlayerCardLevel[var2][var5] << 1)] & 255);
         var3 = var4;
         if (var9 == (short)((this.pGameData.piGameData[this.pGameData.piGameDataPos[PlayerCard[var2][var5] + 170] + this.pGameData.piGameDataXSize[PlayerCard[var2][var5] + 170] * 44 + (PlayerCardLevel[var2][var5] << 1) + 1] & 255) << 8 | this.pGameData.piGameData[this.pGameData.piGameDataPos[PlayerCard[var2][var5] + 170] + this.pGameData.piGameDataXSize[PlayerCard[var2][var5] + 170] * 44 + (PlayerCardLevel[var2][var5] << 1)] & 255)) {
            var3 = var4 + var10;
         }

         ++var5;
         var4 = var3;
         var3 = var6;
      }
   }

   public int GetCardIndexFm(GlobalWork var1, int var2, int var3, int var4) {
      short var5;
      if (PlayerCardFormationCount[var2] > var3 && PlayerCardFormation[var2][var3] != 0) {
         var5 = this.pGameData.piGameData[this.pGameData.piGameDataPos[50] + PlayerCardFormation[var2][var3] * this.pGameData.piGameDataXSize[50] + 5 + var4];
      } else {
         var5 = 0;
      }

      return var5;
   }

   int GetCardLevel(GlobalWork var1, int var2) {
      byte var3 = 11;
      var2 = ConfigData[var2 + 11000] - 1;
      if (var2 > 11) {
         var2 = var3;
      }

      return var2;
   }

   int GetCardNo(GlobalWork var1, int var2, int var3) {
      var3 = var2 * 100 + 30 + 22 + (var3 << 1);
      byte var4 = ConfigData[var3];
      return (ConfigData[var3 + 1] & 255) << 8 | var4 & 255;
   }

   public int GetCardRushRed(GlobalWork var1, int var2) {
      byte var5 = 0;
      int var4 = 0;

      int var3;
      for(var3 = 0; var4 < PlayerCardCount[var2]; ++var4) {
         var3 += (short)((this.pGameData.piGameData[this.pGameData.piGameDataPos[PlayerCard[var2][var4] + 170] + this.pGameData.piGameDataXSize[PlayerCard[var2][var4] + 170] * 40 + (PlayerCardLevel[var2][var4] << 1) + 1] & 255) << 8 | this.pGameData.piGameData[this.pGameData.piGameDataPos[PlayerCard[var2][var4] + 170] + this.pGameData.piGameDataXSize[PlayerCard[var2][var4] + 170] * 40 + (PlayerCardLevel[var2][var4] << 1)] & 255);
      }

      for(var4 = 0; var4 < PlayerCardFormationCount[var2]; ++var4) {
         short var7 = this.pGameData.piGameData[this.pGameData.piGameDataPos[50] + PlayerCardFormation[var2][var4] * this.pGameData.piGameDataXSize[50]];
         short[] var8 = this.pGameData.piGameData;
         int var6 = this.pGameData.piGameDataPos[var7];
         var3 += var8[this.pGameData.piGameDataXSize[var7] * 20 + var6];
      }

      if (var3 < 0) {
         var2 = var5;
      } else {
         var2 = var3;
      }

      return var2;
   }

   public int GetCardSynchro(GlobalWork var1, int var2) {
      byte var7 = 0;
      int var6 = 0;
      int var3 = 0;

      while(true) {
         int var4 = var7;
         int var5 = var3;
         if (var6 >= PlayerCardCount[var2]) {
            while(var4 < PlayerCardFormationCount[var2]) {
               short var9 = this.pGameData.piGameData[this.pGameData.piGameDataPos[50] + PlayerCardFormation[var2][var4] * this.pGameData.piGameDataXSize[50]];
               short[] var8 = this.pGameData.piGameData;
               var3 = this.pGameData.piGameDataPos[var9];
               var5 += var8[this.pGameData.piGameDataXSize[var9] * 7 + var3];
               ++var4;
            }

            return var5 * 10;
         }

         var3 += (short)((this.pGameData.piGameData[this.pGameData.piGameDataPos[PlayerCard[var2][var6] + 170] + this.pGameData.piGameDataXSize[PlayerCard[var2][var6] + 170] * 14 + (PlayerCardLevel[var2][var6] << 1) + 1] & 255) << 8 | this.pGameData.piGameData[this.pGameData.piGameDataPos[PlayerCard[var2][var6] + 170] + this.pGameData.piGameDataXSize[PlayerCard[var2][var6] + 170] * 14 + (PlayerCardLevel[var2][var6] << 1)] & 255);
         ++var6;
      }
   }

   public int GetCardSynchroStock(GlobalWork var1, int var2) {
      byte var7 = 0;
      int var6 = 0;
      int var3 = 0;

      while(true) {
         int var4 = var7;
         int var5 = var3;
         if (var6 >= PlayerCardCount[var2]) {
            while(var4 < PlayerCardFormationCount[var2]) {
               short var9 = this.pGameData.piGameData[this.pGameData.piGameDataPos[50] + PlayerCardFormation[var2][var4] * this.pGameData.piGameDataXSize[50]];
               short[] var8 = this.pGameData.piGameData;
               var3 = this.pGameData.piGameDataPos[var9];
               var5 += var8[(this.pGameData.piGameDataXSize[var9] << 3) + var3];
               ++var4;
            }

            return var5 * 100;
         }

         var3 += (short)((this.pGameData.piGameData[this.pGameData.piGameDataPos[PlayerCard[var2][var6] + 170] + (this.pGameData.piGameDataXSize[PlayerCard[var2][var6] + 170] << 4) + (PlayerCardLevel[var2][var6] << 1) + 1] & 255) << 8 | this.pGameData.piGameData[this.pGameData.piGameDataPos[PlayerCard[var2][var6] + 170] + (this.pGameData.piGameDataXSize[PlayerCard[var2][var6] + 170] << 4) + (PlayerCardLevel[var2][var6] << 1)] & 255);
         ++var6;
      }
   }

   int GetCardVersion(GlobalWork var1, int var2) {
      return ConfigData[var2 + 11400] & 255;
   }

   int GetCharDL(GlobalWork var1, int var2) {
      return ConfigData[var2 * 100 + 30 + 2] & 255;
   }

   int GetCharVersion(GlobalWork var1, int var2) {
      return ConfigData[var2 * 100 + 30 + 3] & 255;
   }

   public int GetCharctorBuy(GlobalWork var1, int var2) {
      byte var3;
      if (var2 < 0) {
         var3 = 0;
      } else {
         var3 = ConfigData[var2 * 100 + 30 + 1];
      }

      return var3;
   }

   public int GetConfigValue(GlobalWork var1, int var2, int var3) {
      int var4 = var2 * 100 + 30 + var3;
      byte var5 = ConfigData[var4];
      byte var6 = ConfigData[var4 + 1];
      return ConfigData[var4 + 2] & 255 | (var5 & 255) << 16 | (var6 & 255) << 8;
   }

   public int GetCost(GlobalWork var1, int var2) {
      int var3 = 98;
      int var4 = Level[var2] + AddLevel[var2];
      short[] var7 = this.ChrGameData[var2 + 3].piGameData;
      int var6 = this.ChrGameData[var2 + 3].piGameDataPos[3];
      int var5 = this.ChrGameData[var2 + 3].piGameDataXSize[3];
      var5 = var7[var6 + 0 + 17];
      if (var4 < 98) {
         var3 = var4;
      }

      for(var4 = 0; var4 <= var3; ++var4) {
         var5 += this.ChrGameData[var2 + 3].piGameData[this.ChrGameData[var2 + 3].piGameDataPos[7] + this.ChrGameData[var2 + 3].piGameDataXSize[7] * var4 + 21];
      }

      return var5;
   }

   public int GetDeffence(GlobalWork var1, int var2) {
      int var3 = 98;
      int var4 = Level[var2] + AddLevel[var2];
      short[] var7 = this.ChrGameData[var2 + 3].piGameData;
      int var6 = this.ChrGameData[var2 + 3].piGameDataPos[3];
      int var5 = this.ChrGameData[var2 + 3].piGameDataXSize[3];
      var5 = var7[var6 + 0 + 14];
      if (var4 < 98) {
         var3 = var4;
      }

      for(var4 = 0; var4 <= var3; ++var4) {
         var5 += this.ChrGameData[var2 + 3].piGameData[this.ChrGameData[var2 + 3].piGameDataPos[7] + this.ChrGameData[var2 + 3].piGameDataXSize[7] * var4 + 3];
      }

      return var5;
   }

   public int GetDeffenceSelect(GlobalWork var1, int var2) {
      byte var4 = 98;
      int var3 = Level[var2] + AddLevel[var2];
      short[] var7 = this.ChrGameData[var2 + 3].piGameData;
      int var5 = this.ChrGameData[var2 + 3].piGameDataPos[3];
      int var6 = this.ChrGameData[var2 + 3].piGameDataXSize[3];
      short var9 = var7[var5 + 0 + 14];
      if (var3 >= 98) {
         var3 = var4;
      }

      int var8 = 0;

      for(var5 = var9 * 10; var8 <= var3; ++var8) {
         var5 += this.ChrGameData[var2 + 3].piGameData[this.ChrGameData[var2 + 3].piGameDataPos[7] + this.ChrGameData[var2 + 3].piGameDataXSize[7] * var8 + 3] * 1000;
      }

      return var5 + 1000;
   }

   byte[] GetDownloadData(GlobalWork var1, String var2) {
      byte[] var4;
      try {
         var4 = Utility.http2data(var2);
      } catch (Exception var3) {
         var4 = null;
      }

      return var4;
   }

   public int GetExp(GlobalWork var1, int var2) {
      return this.GetConfigValue(var1, var2, 53) % 1000;
   }

   int GetGDTAddTicket(GlobalWork var1, int var2, boolean var3) {
      short var6;
      if (this.isMission(var1) == 0) {
         int var4;
         short[] var5;
         if (var3) {
            var5 = this.pGameData.piGameData;
            var4 = this.pGameData.piGameDataPos[165];
            var2 = this.pGameData.piGameDataXSize[165];
            var6 = var5[var4 + 0 + 1];
         } else {
            var5 = this.pGameData.piGameData;
            var2 = this.pGameData.piGameDataPos[165];
            var4 = this.pGameData.piGameDataXSize[165];
            var6 = var5[var2 + 0];
         }
      } else if (var3) {
         var6 = this.pGameData.piGameData[this.pGameData.piGameDataPos[165] + (var2 + 1) * this.pGameData.piGameDataXSize[165] + 1];
      } else {
         var6 = this.pGameData.piGameData[this.pGameData.piGameDataPos[165] + (var2 + 1) * this.pGameData.piGameDataXSize[165]];
      }

      return var6;
   }

   int GetGamePadKey(GlobalWork var1, int var2) {
      int var5 = 0;

      int var4;
      for(int var3 = 0; var3 < this.controller.GetCount(); var5 = var4) {
         var4 = var5;
         if (this.padID[var3] >= 0) {
            var4 = var5 | this.controller.GetKey(this.padID[var3], var2);
         }

         ++var3;
      }

      return var5;
   }

   public int GetHP(GlobalWork var1, int var2) {
      int var3 = 98;
      int var4 = Level[var2] + AddLevel[var2];
      short[] var7 = this.ChrGameData[var2 + 3].piGameData;
      int var5 = this.ChrGameData[var2 + 3].piGameDataPos[3];
      int var6 = this.ChrGameData[var2 + 3].piGameDataXSize[3];
      var5 = var7[var5 + 0 + 11];
      if (var4 < 98) {
         var3 = var4;
      }

      for(var4 = 0; var4 <= var3; ++var4) {
         var5 += this.ChrGameData[var2 + 3].piGameData[this.ChrGameData[var2 + 3].piGameDataPos[7] + this.ChrGameData[var2 + 3].piGameDataXSize[7] * var4];
      }

      return var5;
   }

   public int GetLanguageNo(GlobalWork var1) {
      return iLanguage;
   }

   public int GetLevel(GlobalWork var1, int var2) {
      int var3 = var2 * 100 + 30 + 53;
      byte var5 = ConfigData[var3];
      byte var4 = ConfigData[var3 + 1];
      return (ConfigData[var3 + 2] & 255 | (var5 & 255) << 16 | (var4 & 255) << 8) / 1000 - 1;
   }

   ObjReq GetNewObj(GlobalWork var1) {
      Object var3 = null;
      ObjReq var4 = this.ObjStockNext;
      this.ObjStockNext = this.ObjStockNext.next;
      if (this.ObjStockNext == null) {
         var4 = (ObjReq)var3;
      } else {
         var4.prev = null;
         var4.next = null;

         for(int var2 = 0; var2 < 13; ++var2) {
            var4.lnk[var2] = null;
         }

         var4.x = 0;
         var4.y = 0;
         var4.z = 0;
         var4.ox = 0;
         var4.oy = 0;
         var4.ano = -1;
         var4.img = 0;
         var4.time = 0;
         var4.apt = 0;
         var4.wObjFlag = 0;
         var4.wActFlag = 0;
         var4.prio = -1;
         var4.pal = 0;
         var4.bx = 0;
         var4.by = 0;
         var4.parent = null;
         var4.iActPrio = 0;
         var4.iXSpeed = 0;
         var4.iYSpeed = 0;
         var4.iXAccel = 0;
         var4.iYAccel = 0;
         var4.iLinkNum = 0;
         var4.iAlpha = 0;
         var4.iGlobalAlpha = 0;
         var4.se = -1;
         var4.iXZoom = 100;
         var4.iYZoom = 100;
         var4.iXZoomObj = 100;
         var4.iYZoomObj = 100;
         var4.iOffsetSprXPos = 0;
         var4.iOffsetSprYPos = 0;
         var4.iOffsetSprXSize = 0;
         var4.iOffsetSprYSize = 0;
         var4.iSpriteFlag = 0;
         if (this.pObjReqBuffer == null) {
            this.pObjReqBuffer = var4;
            var4.next = null;
            var4.prev = null;
            this.iObjNum = 1;
         } else {
            var4.next = this.pObjReqBuffer;
            this.pObjReqBuffer.prev = var4;
            var4.prev = null;
            this.pObjReqBuffer = var4;
            ++this.iObjNum;
         }
      }

      return var4;
   }

   public int GetPutCardAttack(GlobalWork var1, int var2) {
      short[] var12 = this.pGameData.piGameData;
      int var4 = this.pGameData.piGameDataPos[155];
      int var3 = this.pGameData.piGameDataXSize[155];
      short var6 = var12[var4 + 0];
      var12 = this.ChrGameData[3].piGameData;
      var4 = this.ChrGameData[3].piGameDataPos[3];
      var3 = this.ChrGameData[3].piGameDataXSize[3];
      short var7 = var12[var4 + 0 + 9];
      int var5 = 0;

      for(var4 = 0; var4 < 8; var5 = var3) {
         int var8 = this.GetCardNo(var1, var2, var4);
         int var9 = this.GetCardLevel(var1, var8);
         var3 = var5;
         if (var8 > 0) {
            var3 = var5;
            if (var9 >= 0) {
               var5 = var5 + (short)((this.pGameData.piGameData[this.pGameData.piGameDataPos[var8 + 170] + this.pGameData.piGameDataXSize[var8 + 170] * 50 + (var9 << 1) + 1] & 255) << 8 | this.pGameData.piGameData[this.pGameData.piGameDataPos[var8 + 170] + this.pGameData.piGameDataXSize[var8 + 170] * 50 + (var9 << 1)] & 255) + (short)((this.pGameData.piGameData[this.pGameData.piGameDataPos[var8 + 170] + this.pGameData.piGameDataXSize[var8 + 170] * 6 + (var9 << 1) + 1] & 255) << 8 | this.pGameData.piGameData[this.pGameData.piGameDataPos[var8 + 170] + this.pGameData.piGameDataXSize[var8 + 170] * 6 + (var9 << 1)] & 255) * 1000;
               short var11 = this.pGameData.piGameData[this.pGameData.piGameDataPos[var8 + 170] + this.pGameData.piGameDataXSize[var8 + 170] * 44 + (var9 << 1) + 1];
               var12 = this.pGameData.piGameData;
               int var10 = this.pGameData.piGameDataPos[var8 + 170];
               var3 = var5;
               if (var7 == (short)(var12[this.pGameData.piGameDataXSize[var8 + 170] * 44 + var10 + (var9 << 1)] & 255 | (var11 & 255) << 8)) {
                  var3 = var5 + var6;
               }
            }
         }

         ++var4;
      }

      return var5;
   }

   public int GetPutCardCost(GlobalWork var1, int var2) {
      int var4 = 0;

      int var5;
      for(int var3 = 0; var3 < 8; var4 = var5) {
         int var6 = this.GetCardNo(var1, var2, var3);
         int var7 = this.GetCardLevel(var1, var6);
         var5 = var4;
         if (var6 > 0) {
            var5 = var4;
            if (var7 >= 0) {
               short var10 = this.pGameData.piGameData[this.pGameData.piGameDataPos[var6 + 170] + this.pGameData.piGameDataXSize[var6 + 170] * 48 + (var7 << 1) + 1];
               short[] var9 = this.pGameData.piGameData;
               int var8 = this.pGameData.piGameDataPos[var6 + 170];
               var5 = var4 + (short)(var9[this.pGameData.piGameDataXSize[var6 + 170] * 48 + var8 + (var7 << 1)] & 255 | (var10 & 255) << 8);
            }
         }

         ++var3;
      }

      return var4;
   }

   public int GetPutCardDefence(GlobalWork var1, int var2) {
      short[] var12 = this.pGameData.piGameData;
      int var3 = this.pGameData.piGameDataPos[155];
      int var4 = this.pGameData.piGameDataXSize[155];
      short var6 = var12[var3 + 0];
      var12 = this.ChrGameData[3].piGameData;
      var4 = this.ChrGameData[3].piGameDataPos[3];
      var3 = this.ChrGameData[3].piGameDataXSize[3];
      short var7 = var12[var4 + 0 + 9];
      int var5 = 0;

      for(var4 = 0; var4 < 8; var5 = var3) {
         int var8 = this.GetCardNo(var1, var2, var4);
         int var9 = this.GetCardLevel(var1, var8);
         var3 = var5;
         if (var8 > 0) {
            var3 = var5;
            if (var9 >= 0) {
               var5 = var5 + (short)((this.pGameData.piGameData[this.pGameData.piGameDataPos[var8 + 170] + this.pGameData.piGameDataXSize[var8 + 170] * 52 + (var9 << 1) + 1] & 255) << 8 | this.pGameData.piGameData[this.pGameData.piGameDataPos[var8 + 170] + this.pGameData.piGameDataXSize[var8 + 170] * 52 + (var9 << 1)] & 255) + (short)((this.pGameData.piGameData[this.pGameData.piGameDataPos[var8 + 170] + this.pGameData.piGameDataXSize[var8 + 170] * 12 + (var9 << 1) + 1] & 255) << 8 | this.pGameData.piGameData[this.pGameData.piGameDataPos[var8 + 170] + this.pGameData.piGameDataXSize[var8 + 170] * 12 + (var9 << 1)] & 255) * 1000;
               short var10 = this.pGameData.piGameData[this.pGameData.piGameDataPos[var8 + 170] + this.pGameData.piGameDataXSize[var8 + 170] * 44 + (var9 << 1) + 1];
               var12 = this.pGameData.piGameData;
               int var11 = this.pGameData.piGameDataPos[var8 + 170];
               var3 = var5;
               if (var7 == (short)(var12[this.pGameData.piGameDataXSize[var8 + 170] * 44 + var11 + (var9 << 1)] & 255 | (var10 & 255) << 8)) {
                  var3 = var5 + var6;
               }
            }
         }

         ++var4;
      }

      return var5;
   }

   byte[] GetResData2(GlobalWork var1, int var2, int var3) {
      return null;
   }

   public String GetResName2(GlobalWork var1, int var2, int var3) {
      int var5 = iLanguage * 17;
      int var4 = var2 + var5;
      String[] strs = null;
      if (var2 >= 6 && var2 <= 8 && !slotpath.isEmpty() || !slotprefix.isEmpty()) {
          strs = new String[this.strDataFolder2.length];
          for (int i = 0; i < strs.length; i++) strs[i] = this.strDataFolder2[i];
          this.strDataFolder2 = this.strDataFolderC;
      }
      String var6 = this.strDataFolder2[var4];
      String var7;
      if (var2 == 6) {
         var7 = slotpath + var6 + Utility.InttoString(2, var3) + slotprefix;
      } else {
         switch(var2) {
         case 7:
            if (var3 < 255) {
               var7 = var6 + Utility.InttoString(2, var3);
            } else {
               var7 = this.strDataFolder2[var5 + 16] + Utility.InttoString(3, var3 - 255);
            }
            var7 = slotpath + var7 + slotprefix;
            break;
         case 8:
            var7 = slotpath + var6 + "00" + Utility.InttoString(2, var3) + slotprefix;
            break;
         default:
            if (var2 >= 2 && var2 <= 3) {
               var7 = var6 + Utility.InttoString(2, var3);
            } else if (var2 >= 4 && var2 <= 5) {
               var7 = var6 + Utility.InttoString(2, var3);
            } else if (var2 == 9) {
               var7 = this.strDataFolder2[var4 + var3];
            } else {
               var7 = var6;
               if (var2 != 13) {
                  var7 = var6;
                  if (var2 == 1) {
                     var7 = var6;
                     if (var3 > 0) {
                        var7 = this.strDataFolder2[var4 + 1] + Utility.InttoString(2, var3 - 1);
                     }
                  }
               }
            }
         }
      }
      if (strs != null) {
          for (int i = 0; i < strs.length; i++) {
              this.strDataFolder2[i] = strs[i];
              if (!CheckSlot(var1, var7)) var7 = var7.replace(this.strDataFolderC[i], this.strDataFolder2[i]);
          }
      }
      return var7;
   }

   public int GetRushCount(GlobalWork var1, int var2) {
      return 1;
   }

   int GetStagePoint(GlobalWork var1, int var2) {
      byte var4 = 2;
      byte var3;
      if (iPlayMode == 8) {
         var3 = var4;
      } else if (iPlayMode == 2) {
         var3 = 0;
      } else {
         var3 = var4;
         if (this.isMission(var1) == 0) {
            var3 = var4;
            if (iPlayMode == 0) {
               switch(var2) {
               case 0:
               case 1:
               case 2:
               case 3:
                  var3 = 1;
                  break;
               default:
                  var3 = var4;
               }
            }
         }
      }

      return var3;
   }

   String GetString(GlobalWork var1, int var2, int var3, int var4) {
      String var13 = null;
      int var6;
      int var7;
      short var8;
      int var9;
      short[] var11;
      short var15;
      int var10000;
      short var16;
      switch(var2) {
      case 0:
         var7 = 0;

         for(var6 = 0; var7 < var4; var6 += ((var8 & 255) << 8 | var16 & 255) + 2) {
            var11 = this.pGameData.piGameData;
            var9 = this.pGameData.piGameDataPos[var3];
            var10000 = this.pGameData.piGameDataXSize[var3];
            var8 = var11[var9 + 0 + var6];
            var11 = this.pGameData.piGameData;
            var9 = this.pGameData.piGameDataPos[var3];
            var10000 = this.pGameData.piGameDataXSize[var3];
            var16 = var11[var9 + 0 + var6 + 1];
            ++var7;
         }

         var11 = this.pGameData.piGameData;
         var7 = this.pGameData.piGameDataPos[var3];
         var10000 = this.pGameData.piGameDataXSize[var3];
         var15 = var11[var7 + 0 + var6];
         var11 = this.pGameData.piGameData;
         var4 = this.pGameData.piGameDataPos[var3];
         var10000 = this.pGameData.piGameDataXSize[var3];
         var8 = var11[var4 + 0 + var6 + 1];
         var4 = var6 + 2;
         var6 = (var15 & 255) << 8 | var8 & 255;
         break;
      case 1:
         var7 = 0;

         for(var6 = 0; var7 < var4; ++var7) {
            var11 = this.pTextData.piGameData;
            var9 = this.pTextData.piGameDataPos[var3];
            var10000 = this.pTextData.piGameDataXSize[var3];
            var16 = var11[var9 + 0 + var6];
            var11 = this.pTextData.piGameData;
            int var10 = this.pTextData.piGameDataPos[var3];
            var10000 = this.pTextData.piGameDataXSize[var3];
            var6 += ((var16 & 255) << 8 | var11[var10 + 0 + var6 + 1] & 255) + 2;
         }

         var11 = this.pTextData.piGameData;
         var4 = this.pTextData.piGameDataPos[var3];
         var10000 = this.pTextData.piGameDataXSize[var3];
         var15 = var11[var4 + 0 + var6];
         var11 = this.pTextData.piGameData;
         var4 = this.pTextData.piGameDataPos[var3];
         var10000 = this.pTextData.piGameDataXSize[var3];
         var8 = var11[var4 + 0 + var6 + 1];
         var4 = var6 + 2;
         var6 = (var15 & 255) << 8 | var8 & 255;
         break;
      default:
         return var13;
      }

      if (var6 > 0) {
         byte[] var17 = new byte[var6];

         for(var7 = 0; var7 < var6; ++var4) {
            byte var5;
            short[] var14;
            switch(var2) {
            case 0:
               var14 = this.pGameData.piGameData;
               var9 = this.pGameData.piGameDataPos[var3];
               var10000 = this.pGameData.piGameDataXSize[var3];
               var5 = (byte)var14[var9 + 0 + var4];
               break;
            case 1:
               var14 = this.pTextData.piGameData;
               var9 = this.pTextData.piGameDataPos[var3];
               var10000 = this.pTextData.piGameDataXSize[var3];
               var5 = (byte)var14[var9 + 0 + var4];
               break;
            default:
               var5 = 0;
            }

            var17[var7] = var5;
            ++var7;
         }

         try {
            var13 = new String(var17, "utf-8");
         } catch (Exception var12) {
            var13 = "";
         }
      }

      return var13;
   }

   public int GetSynchro(GlobalWork var1, int var2) {
      int var4 = 98;
      int var3 = Level[var2] + AddLevel[var2];
      short[] var7 = this.ChrGameData[var2 + 3].piGameData;
      int var6 = this.ChrGameData[var2 + 3].piGameDataPos[3];
      int var5 = this.ChrGameData[var2 + 3].piGameDataXSize[3];
      short var8 = var7[var6 + 0 + 8];
      if (var3 < 98) {
         var4 = var3;
      }

      var3 = var8 * 100;

      short var9;
      for(var5 = 0; var5 <= var4; var3 += var9) {
         var9 = this.ChrGameData[var2 + 3].piGameData[this.ChrGameData[var2 + 3].piGameDataPos[7] + this.ChrGameData[var2 + 3].piGameDataXSize[7] * var5 + 2];
         ++var5;
      }

      if (var3 == 0) {
         var2 = 1;
      } else {
         var2 = var3;
      }

      return var2;
   }

   int GetTicket(GlobalWork var1) {
      return ConfigData[12523] & 255 | (ConfigData[12524] & 255) << 8;
   }

   public void ImageDrawSet(GlobalWork var1, int var2, int var3, int var4, int var5, int var6, int var7, int var8, int var9) {
      TCB var10 = this._TaskMake(var1, 119, var2);
      var10._work[0] = var3;
      var10._work[1] = var4;
      var10._work[2] = var5;
      var10._work[3] = var6;
      var10._work[4] = var7;
      var10._work[5] = var8;
      var10._work[6] = var9;
   }

   public boolean Init(GlobalWork var1) {
      boolean var4 = true;
      if (!this.InitGameData(var1)) {
         var4 = false;
      } else {
         this.iObjNum = 0;
         if (this.SortTable != null) {
            this.SortTable = null;
         }

         if (this.ObjStock != null) {
            this.ObjStock = null;
         }

         System.gc();

         try {
            Thread.sleep(15L);
         } catch (Exception var6) {
         }

         this.SortTable = new ObjReq[1200];
         this.ObjStock = new ObjReq[1200];

         int var2;
         for(var2 = 0; var2 < 1200; ++var2) {
            this.ObjStock[var2] = null;
            this.ObjStock[var2] = new ObjReq();
         }

         this.ObjStock[0].next = this.ObjStock[1];
         this.ObjStock[0].prev = null;

         for(var2 = 0; var2 < 13; ++var2) {
            this.ObjStock[0].lnk[var2] = null;
         }

         int var3;
         for(var2 = 1; var2 < 1199; ++var2) {
            this.ObjStock[var2].next = this.ObjStock[var2 + 1];
            this.ObjStock[var2].prev = this.ObjStock[var2 - 1];

            for(var3 = 0; var3 < 13; ++var3) {
               this.ObjStock[var2].lnk[var3] = null;
            }
         }

         this.ObjStock[var2].next = null;
         this.ObjStock[var2].prev = this.ObjStock[var2 - 1];

         for(var3 = 0; var3 < 13; ++var3) {
            this.ObjStock[var2].lnk[var3] = null;
         }

         this.ObjStockNext = this.ObjStock[0];
         this.pObjReqBuffer = null;

         for(var2 = 0; var2 < 31; ++var2) {
            CreatedAct[var2] = -1;
            LoadFilter[var2] = 0;
         }

         iTaskLoop = 0;
         iSkipFrame = 1;
         iSkipSpeed = 1;

         for(var2 = 0; var2 < 1170; ++var2) {
            this.TCBList[var2] = null;
            this.TCBList[var2] = new TCB();
         }

         tcbHead = this.TCBList[0];
         tcbNow = this.TCBList[1];
         tcbStock = this.TCBList[1];

         for(var2 = 1; var2 < 1169; ++var2) {
            this.TCBList[var2].next = this.TCBList[var2 + 1];
         }

         tcbNow = null;

         for(var2 = 0; var2 < 31; ++var2) {
            this.ChrGameData[var2] = PrivGameData.newGameDataInstance();
         }

         iReqSENo = -1;
         iPlayBGMNo = -1;
         this.InitSE(var1);
         if (this.stringTexture != null) {
            this.stringTexture = new StringTexture[2];
            this.stringTexture[0] = new StringTexture();
            this.stringTexture[1] = new StringTexture();
         }

         this._TaskMake(var1, 682, 8192);
         bPause = false;
         bDrawSkip = false;
         bDrawLoading = false;
         _screeneffect[0] = 0;
         _screeneffect[1] = 0;
         _screeneffect[2] = 0;
         _screenoffect_frame[0] = 0;
         _screenoffect_frame[1] = 0;
         _screenoffect_frame[2] = 0;
         _screeneffect[3] = 100;
         _screeneffect[4] = 100;
         _screeneffect[5] = 100;
         _screenoffect_frame[3] = 100;
         _screenoffect_frame[4] = 100;
         _screenoffect_frame[5] = 100;
         iBackXSize = 0;
         iNewsEnd = 0;
      }

      return var4;
   }

   public void InitAutoCardBuf(GlobalWork var1, int var2, int var3, int var4) {
      iCardBufCount = 0;

      int var6;
      int var7;
      for(var6 = 1; var6 < 90; ++var6) {
         var7 = this.GetCardLevel(var1, var6);
         if ((var7 >= 0 || var3 == -1) && (var3 >= 0 || this.pGameData.piGameData[this.pGameData.piGameDataPos[136] + this.pGameData.piGameDataXSize[136] * var6] == 1 && var3 == -2 || this.pGameData.piGameData[this.pGameData.piGameDataPos[136] + this.pGameData.piGameDataXSize[136] * var6 + 1] == 1 && var3 == -1) && ((short)((this.pGameData.piGameData[this.pGameData.piGameDataPos[var6 + 170] + this.pGameData.piGameDataXSize[var6 + 170] * 48 + (var7 << 1) + 1] & 255) << 8 | this.pGameData.piGameData[this.pGameData.piGameDataPos[var6 + 170] + this.pGameData.piGameDataXSize[var6 + 170] * 48 + (var7 << 1)] & 255) <= var2 || var3 == -1)) {
            iCardBuf[iCardBufCount] = var6;
            if (var3 == -1) {
               bCardLevelBuf[iCardBufCount] = 0;
            } else {
               bCardLevelBuf[iCardBufCount] = (byte)var7;
            }

            ++iCardBufCount;
         }
      }

      if (var4 > 0) {
         int var8 = var4 - 1;

         for(var3 = 0; var3 < iCardBufCount - 1; ++var3) {
            short var11;
            switch(var8) {
            case 0:
               var2 = 100 - (short)((this.pGameData.piGameData[this.pGameData.piGameDataPos[iCardBuf[var3] + 170] + this.pGameData.piGameDataXSize[iCardBuf[var3] + 170] * 44 + (bCardLevelBuf[var3] << 1) + 1] & 255) << 8 | this.pGameData.piGameData[this.pGameData.piGameDataPos[iCardBuf[var3] + 170] + this.pGameData.piGameDataXSize[iCardBuf[var3] + 170] * 44 + (bCardLevelBuf[var3] << 1)] & 255);
               break;
            case 1:
               var11 = (short)((this.pGameData.piGameData[this.pGameData.piGameDataPos[iCardBuf[var3] + 170] + this.pGameData.piGameDataXSize[iCardBuf[var3] + 170] * 50 + (bCardLevelBuf[var3] << 1) + 1] & 255) << 8 | this.pGameData.piGameData[this.pGameData.piGameDataPos[iCardBuf[var3] + 170] + this.pGameData.piGameDataXSize[iCardBuf[var3] + 170] * 50 + (bCardLevelBuf[var3] << 1)] & 255);
               var2 = (short)((this.pGameData.piGameData[this.pGameData.piGameDataPos[iCardBuf[var3] + 170] + this.pGameData.piGameDataXSize[iCardBuf[var3] + 170] * 6 + (bCardLevelBuf[var3] << 1) + 1] & 255) << 8 | this.pGameData.piGameData[this.pGameData.piGameDataPos[iCardBuf[var3] + 170] + this.pGameData.piGameDataXSize[iCardBuf[var3] + 170] * 6 + (bCardLevelBuf[var3] << 1)] & 255) * 1000 + var11;
               break;
            default:
               var11 = (short)((this.pGameData.piGameData[this.pGameData.piGameDataPos[iCardBuf[var3] + 170] + this.pGameData.piGameDataXSize[iCardBuf[var3] + 170] * 52 + (bCardLevelBuf[var3] << 1) + 1] & 255) << 8 | this.pGameData.piGameData[this.pGameData.piGameDataPos[iCardBuf[var3] + 170] + this.pGameData.piGameDataXSize[iCardBuf[var3] + 170] * 52 + (bCardLevelBuf[var3] << 1)] & 255);
               var2 = (short)((this.pGameData.piGameData[this.pGameData.piGameDataPos[iCardBuf[var3] + 170] + this.pGameData.piGameDataXSize[iCardBuf[var3] + 170] * 12 + (bCardLevelBuf[var3] << 1) + 1] & 255) << 8 | this.pGameData.piGameData[this.pGameData.piGameDataPos[iCardBuf[var3] + 170] + this.pGameData.piGameDataXSize[iCardBuf[var3] + 170] * 12 + (bCardLevelBuf[var3] << 1)] & 255) * 1000 + var11;
            }

            var4 = var3 + 1;

            for(var6 = var2; var4 < iCardBufCount; var6 = var7) {
               switch(var8) {
               case 0:
                  var2 = 100 - (short)((this.pGameData.piGameData[this.pGameData.piGameDataPos[iCardBuf[var4] + 170] + this.pGameData.piGameDataXSize[iCardBuf[var4] + 170] * 44 + (bCardLevelBuf[var4] << 1) + 1] & 255) << 8 | this.pGameData.piGameData[this.pGameData.piGameDataPos[iCardBuf[var4] + 170] + this.pGameData.piGameDataXSize[iCardBuf[var4] + 170] * 44 + (bCardLevelBuf[var4] << 1)] & 255);
                  break;
               case 1:
                  var2 = (short)((this.pGameData.piGameData[this.pGameData.piGameDataPos[iCardBuf[var4] + 170] + this.pGameData.piGameDataXSize[iCardBuf[var4] + 170] * 50 + (bCardLevelBuf[var4] << 1) + 1] & 255) << 8 | this.pGameData.piGameData[this.pGameData.piGameDataPos[iCardBuf[var4] + 170] + this.pGameData.piGameDataXSize[iCardBuf[var4] + 170] * 50 + (bCardLevelBuf[var4] << 1)] & 255) + (short)((this.pGameData.piGameData[this.pGameData.piGameDataPos[iCardBuf[var4] + 170] + this.pGameData.piGameDataXSize[iCardBuf[var4] + 170] * 6 + (bCardLevelBuf[var4] << 1) + 1] & 255) << 8 | this.pGameData.piGameData[this.pGameData.piGameDataPos[iCardBuf[var4] + 170] + this.pGameData.piGameDataXSize[iCardBuf[var4] + 170] * 6 + (bCardLevelBuf[var4] << 1)] & 255) * 1000;
                  break;
               default:
                  var2 = (short)((this.pGameData.piGameData[this.pGameData.piGameDataPos[iCardBuf[var4] + 170] + this.pGameData.piGameDataXSize[iCardBuf[var4] + 170] * 52 + (bCardLevelBuf[var4] << 1) + 1] & 255) << 8 | this.pGameData.piGameData[this.pGameData.piGameDataPos[iCardBuf[var4] + 170] + this.pGameData.piGameDataXSize[iCardBuf[var4] + 170] * 52 + (bCardLevelBuf[var4] << 1)] & 255) + (short)((this.pGameData.piGameData[this.pGameData.piGameDataPos[iCardBuf[var4] + 170] + this.pGameData.piGameDataXSize[iCardBuf[var4] + 170] * 12 + (bCardLevelBuf[var4] << 1) + 1] & 255) << 8 | this.pGameData.piGameData[this.pGameData.piGameDataPos[iCardBuf[var4] + 170] + this.pGameData.piGameDataXSize[iCardBuf[var4] + 170] * 12 + (bCardLevelBuf[var4] << 1)] & 255) * 1000;
               }

               var7 = var6;
               if (var2 > var6) {
                  var6 = iCardBuf[var3];
                  int[] var9 = iCardBuf;
                  var9[var3] = var9[var4];
                  iCardBuf[var4] = var6;
                  byte var5 = bCardLevelBuf[var3];
                  byte[] var10 = bCardLevelBuf;
                  var10[var3] = var10[var4];
                  bCardLevelBuf[var4] = var5;
                  var7 = var2;
               }

               ++var4;
            }
         }
      }

   }

   void InitCard(GlobalWork var1) {
      byte var4 = 0;
      int var3 = 0;

      while(true) {
         int var2 = var4;
         if (var3 >= 90) {
            while(var2 < this.pGameData.piGameDataYSize[160]) {
               this.AddCard(var1, this.pGameData.piGameData[this.pGameData.piGameDataPos[160] + this.pGameData.piGameDataXSize[160] * var2], this.pGameData.piGameData[this.pGameData.piGameDataPos[160] + this.pGameData.piGameDataXSize[160] * var2 + 1]);
               ++var2;
            }

            ConfigData[11000] = 1;
            return;
         }

         ConfigData[var3 + 11000] = 0;
         ++var3;
      }
   }

   public void InitCharAttr(GlobalWork var1) {
      int var2 = 1;
      iCardAttr[0] = 0;
      iCardAttr[1] = 0;
      iCardAttr[2] = 0;

      for(iCardAttr[3] = 0; var2 < 90; ++var2) {
         int var3 = this.GetCardLevel(var1, var2);
         if (this.GetCardLevel(var1, var2) >= 0) {
            int[] var5 = iCardAttr;
            short var4 = this.pGameData.piGameData[this.pGameData.piGameDataPos[var2 + 170] + this.pGameData.piGameDataXSize[var2 + 170] * 44 + (var3 << 1) + 1];
            short var6 = (short)(this.pGameData.piGameData[(var3 << 1) + this.pGameData.piGameDataPos[var2 + 170] + this.pGameData.piGameDataXSize[var2 + 170] * 44] & 255 | (var4 & 255) << 8);
            int var10002 = var5[var6]++;
         }
      }

   }

   boolean InitGameData(GlobalWork var1) {
      if (this.pGameData != null) {
         this.pGameData.Dispose(var1);
         this.pGameData = null;
      }

      this.pGameData = PrivGameData.newGameDataInstance();
      this.pGameData.Init(var1, this.GetResName2(var1, 14, 0), 3, 0);
      if (this.pTextData != null) {
         this.pTextData.Dispose(var1);
         this.pTextData = null;
      }

      this.pTextData = PrivGameData.newGameDataInstance();
      this.pTextData.Init(var1, this.GetResName2(var1, 15, 0), 3, 0);
      return true;
   }

   /*public void InitSE(GlobalWork var1) {
      byte var3 = 0;

      int var2;
      for(var2 = 0; var2 < 5; ++var2) {
         iReqSEBuf[var2] = -1;
      }

      iReqSECount = 0;
      SoundEffect.getInstance().dispose();

      for(var2 = var3; var2 < 80; ++var2) {
         SoundEffect.getInstance().load(var1.context, "se_" + Utility.InttoString(2, var2));
      }

   }*/

   void InitTicket(GlobalWork var1) {
      short[] var4 = this.pGameData.piGameData;
      int var3 = this.pGameData.piGameDataPos[162];
      int var2 = this.pGameData.piGameDataXSize[162];
      short var5 = var4[var3 + 0];
      ConfigData[12523] = (byte)var5;
      ConfigData[12524] = (byte)(var5 >> 8);
   }

   public void LIFE_ADD(GlobalWork var1, int var2, int var3) {
      if (iTimer != 0 && Life[1 - var2] > 0) {
         int[] var4 = Life;
         var4[var2] += var3;
         if (Life[var2] > PlayerLife[var2]) {
            Life[var2] = PlayerLife[var2];
         }

         OldLife[var2] = Life[var2];
      }

   }

   public void LIFE_DEC(GlobalWork var1, int var2, int var3) {
      if (iTimer != 0 && Life[1 - var2] > 0) {
         short[] var6 = this.pGameData.piGameData;
         int var4 = this.pGameData.piGameDataPos[166];
         int var5 = this.pGameData.piGameDataXSize[166];
         if (var6[var4 + 0] == 0 || var2 != 0) {
            OldLifeWait[var2] = 1;
            int[] var7 = Life;
            var7[var2] -= var3;
            if (Life[var2] < 0) {
               Life[var2] = 0;
            }

            if (iPlayMode == 2 && Life[var2] == 0) {
               Life[var2] = 1;
            }
         }
      }

   }

   /*boolean LoadingProcess(GlobalWork var1) {
      boolean var3 = true;
      int var2 = iLoadingType++;
      if (var2 >= 31) {
         this.SoundLoad(var1);
      } else {
         this.ChrSoundCount[var2] = 0;
         if (Create[var2] == -1) {
            LoadFilter[var2] = 0;
            var3 = false;
         } else {
            if (!this.ChrGameData[var2].Init(var1, this.GetResName2(var1, this.IDList[var2], LoadData[var2]), 2, LoadFilter[var2])) {
               bDLError = true;
            }

            LoadFilter[var2] = 0;
            var3 = false;
         }
      }

      return var3;
   }*/

   void MissionClear(GlobalWork var1) {
      if (ConfigData[12527] == 0) {
         ConfigData[12527] = 1;
         this._FILESave(var1);
      }

   }

   int MissionLifeCheck(GlobalWork var1, int var2, int var3) {
      byte var4;
      if (this.isMission(var1) == 0 && var3 <= 3 && iPlayMode != 8) {
         var4 = 1;
      } else {
         var4 = 0;
      }

      return var4;
   }

   void MissionLoad(GlobalWork var1) {
      if (this.isMission(var1) == 0) {
         byte var2 = ConfigData[12528];
         iStage = var2;
         iStageCPU = var2;
         Score[0] = (ConfigData[12530] & 255) << 16;
         int[] var3 = Score;
         var3[0] += (ConfigData[12531] & 255) << 8;
         var3 = Score;
         var3[0] += ConfigData[12532] & 255;
      }

   }

   void MissionSave(GlobalWork var1, int var2) {
      if (this.isMission(var1) == 0 && iPlayMode != 8) {
         ConfigData[12528] = (byte)var2;
         byte[] var3 = ConfigData;
         var3[12529] = (byte)(var3[12529] | 1 << var2);
         ConfigData[12530] = (byte)(Score[0] >> 16);
         ConfigData[12531] = (byte)(Score[0] >> 8);
         ConfigData[12532] = (byte)Score[0];
      }

   }

   boolean MissionText(GlobalWork var1, int var2) {
      boolean var3 = true;
      if ((ConfigData[12529] & 1 << var2) == 0) {
         var3 = false;
      }

      return var3;
   }

   boolean PushCheck(GlobalWork var1, int var2, int var3) {
      boolean var4 = true;
      if (Math.abs((tcbPlayer[0].obj.x >> 16) - (tcbPlayer[1].obj.x >> 16)) >= 240) {
         if (var2 == 0) {
            if (CPURand[0] % 100 < this.pGameData.piGameData[this.pGameData.piGameDataPos[3] + this.pGameData.piGameDataXSize[3] * 18 + CPULevel[var3]] && (tcbPlayer[var3].obj.ano == 1 || tcbPlayer[var3].obj.ano == 2 || tcbPlayer[var3].obj.ano == 3 || tcbPlayer[var3].obj.ano == 5 || tcbPlayer[var3].obj.ano == 6 || tcbPlayer[var3].obj.ano == 7 || tcbPlayer[var3].obj.ano == 8 || tcbPlayer[var3].obj.ano == 9 || tcbPlayer[var3].obj.ano == 4 || tcbPlayer[var3].obj.ano == 81 || tcbPlayer[var3].obj.ano == 10 || tcbPlayer[var3].obj.ano == 11 || tcbPlayer[var3].obj.ano == 12 || tcbPlayer[var3].obj.ano == 0) && Synchro[var3] >= 100) {
               return var4;
            }
         } else if ((tcbPlayer[var3].obj.ano == 1 || tcbPlayer[var3].obj.ano == 2 || tcbPlayer[var3].obj.ano == 3 || tcbPlayer[var3].obj.ano == 5 || tcbPlayer[var3].obj.ano == 6 || tcbPlayer[var3].obj.ano == 7 || tcbPlayer[var3].obj.ano == 8 || tcbPlayer[var3].obj.ano == 9 || tcbPlayer[var3].obj.ano == 4 || tcbPlayer[var3].obj.ano == 81 || tcbPlayer[var3].obj.ano == 10 || tcbPlayer[var3].obj.ano == 11 || tcbPlayer[var3].obj.ano == 12 || tcbPlayer[var3].obj.ano == 0) && Synchro[var3] >= 100) {
            return var4;
         }
      }

      var4 = false;
      return var4;
   }

   public void PushSE(GlobalWork var1, int var2) {
      if (iReqSECount < 4) {
         iReqSEBuf[iReqSECount] = iReqSENo;
         ++iReqSECount;
      }

      iReqSENo = -1;
   }

   void ReleaseAllImage(GlobalWork var1) {
      for(int var2 = 0; var2 < 31; ++var2) {
         this.ReleaseImage(var1, var2);
      }

   }

   public void ReleaseFramebuffer(GlobalWork var1) {
      if (this.osb != null) {
         this.osb.Dispose(var1.gl);
         this.osb = null;
      }

   }

   void ReleaseImage(GlobalWork var1, int var2) {
   }

   boolean RushCheck(GlobalWork var1) {
      boolean var2 = true;
      if (Life[0] > 0 && Life[1] > 0) {
         if (tcbPlayer[0].obj.ano != 51 && tcbPlayer[0].obj.ano != 55 && tcbPlayer[1].obj.ano != 51 && tcbPlayer[1].obj.ano != 55 && tcbPlayer[0].obj.ano != 61 && tcbPlayer[0].obj.ano != 62 && tcbPlayer[1].obj.ano != 61 && tcbPlayer[1].obj.ano != 62 && tcbPlayer[0].obj.ano != 312 && tcbPlayer[1].obj.ano != 312 && tcbPlayer[0].obj.ano != 310 && tcbPlayer[1].obj.ano != 310) {
            if (tcbPlayer[0].md == 911 || tcbPlayer[0].md == 912 || tcbPlayer[0].md == 913 || tcbPlayer[0].md == 914 || tcbPlayer[0].md == 915 || tcbPlayer[0].md == 911 || tcbPlayer[0].md == 912 || tcbPlayer[0].md == 913 || tcbPlayer[0].md == 914 || tcbPlayer[0].md == 915) {
               var2 = false;
            }
         } else {
            var2 = false;
         }
      } else {
         var2 = false;
      }

      return var2;
   }

   boolean RushGoCheck(GlobalWork var1, int var2) {
      boolean var4 = true;
      int var3 = 1 - var2;
      if (!AICtrl[var2] || var2 != 1 || iTimer <= 0 || iTCBReqNum[var3] > 0 || (tcbPlayer[var2].wFlag & 1) != 0 || (tcbPlayer[var2].wFlag & 4096) != 0 || Math.abs(tcbPlayer[var2].obj.y - 15728640 - (tcbPlayer[var3].obj.y - 15728640)) >> 16 >= 48) {
         var4 = false;
      }

      return var4;
   }

   /*public void SYNCHRO_ADD(GlobalWork var1, int var2, int var3) {
      if (Life[var2] != 0 && iTimer != 0) {
         int[] var4 = Synchro;
         var4[var2] += var3;
         if (Synchro[var2] > SynchroMax[var2]) {
            Synchro[var2] = SynchroMax[var2];
         }
      }

   }

   public void SYNCHRO_DEC(GlobalWork var1, int var2, int var3) {
      int[] var4 = Synchro;
      var4[var2] -= var3;
      if (Synchro[var2] < 0) {
         Synchro[var2] = 0;
      }

   }*/

   public void SaveConfig(GlobalWork var1) {
      this._FILELoad(var1);
   }

   public boolean SelfDamage(GlobalWork var1, int var2, int var3, int var4) {
      if (HitActNo[var2] == -1) {
         OldLifeSet[var2] = true;
      }

      if (Life[var2] <= var3) {
         Life[var2] = 1;
      } else {
         this.LIFE_DEC(var1, var2, var3);
      }

      if ((iPlayMode == 2 || this.MissionLifeCheck(var1, var2, iStage) != 0) && Life[var2] <= 0) {
         Life[var2] = 1;
      }

      return true;
   }

   void SetBinary(GlobalWork var1, int var2, int var3, int var4) {
      byte var5 = 0;
      iBinarySize = 0;
      pBinaryData = null;
      String var7 = "";
      String var6;
      if (var2 != 0) {
         var6 = var7;
         if (var2 == 1) {
            switch(var4) {
            case 0:
               var6 = this.strDataFolder2[6] + Utility.InttoString(2, var3);
               break;
            case 1:
               var6 = this.strDataFolder2[7] + Utility.InttoString(2, var3);
               break;
            case 2:
               var6 = this.strDataFolder2[8] + Utility.InttoString(4, var3);
               break;
            default:
               var6 = var7;
            }
         }
      } else {
         if (var3 == 0) {
            return;
         }

         var6 = this.strDataFolder2[16] + Utility.InttoString(3, var3);
      }

      if (var6.length() > 0) {
         for(var2 = var5; var2 < 2; ++var2) {
            if (var2 == 0) {
               try {
                  pBinaryData = Utility.readDataRaw(var1.context, var6);
               } catch (Exception var8) {
                  pBinaryData = null;
               }
            } else {
               pBinaryData = Utility.readDataFile(var1.context, var6 + ".pac");
            }

            if (pBinaryData != null) {
               iBinarySize = pBinaryData.length;
               break;
            }
         }
      }

   }

   void SetCardNo(GlobalWork var1, int var2, int var3, int var4) {
      var2 = var2 * 100 + 30 + 22 + (var3 << 1);
      ConfigData[var2] = (byte)var4;
      ConfigData[var2 + 1] = (byte)(var4 >> 8);
   }

   void SetCardVersion(GlobalWork var1, int var2, int var3) {
      ConfigData[var2 + 11400] = (byte)var3;
   }

   void SetCharDL(GlobalWork var1, int var2) {
      ConfigData[var2 * 100 + 30 + 2] = 1;
   }

   void SetCharVersion(GlobalWork var1, int var2, int var3) {
      ConfigData[var2 * 100 + 30 + 3] = (byte)var3;
   }

   void SetCharVisible(GlobalWork var1, int var2) {
      ConfigData[var2 * 100 + 30 + 1] = 1;
      this._FILESave(var1);
   }

   void SetDefaultOpen(GlobalWork var1) {
      ConfigData[1] = 1;

      for(int var2 = 0; var2 < this.pGameData.piGameDataYSize[158]; ++var2) {
         if (var2 < 13) {
            short var3 = this.pGameData.piGameData[this.pGameData.piGameDataPos[158] + this.pGameData.piGameDataXSize[158] * var2];
            if (this.pGameData.piGameData[this.pGameData.piGameDataPos[158] + this.pGameData.piGameDataXSize[158] * var2 + 1] != 0) {
               ConfigData[var3 * 100 + 30 + 85] = 1;
            }

            ConfigData[var3 * 100 + 30 + 1] = 1;
         }
      }

      this._FILESave(var1);
   }

   /*void SetLoad(GlobalWork var1, boolean var2) {
      LoadData[0] = 0;
      LoadData[30] = 0;
      LoadData[29] = 0;

      int var3;
      for(var3 = 0; var3 < 31; ++var3) {
         Create[var3] = -1;
         if (this.ChrGameData[var3] == null) {
            this.ChrGameData[var3] = PrivGameData.newGameDataInstance();
         }

         if (LoadData[var3] != -1) {
            int var4 = this.IDList[var3] + LoadData[var3];
            if (CreatedAct[var3] != var4) {
               this.ChrGameData[var3].Dispose(var1);
               CreatedAct[var3] = var4;
               Create[var3] = var4;
            }
         } else if (CreatedAct[var3] != -1) {
            this.ChrGameData[var3].Dispose(var1);
            CreatedAct[var3] = -1;
            LoadFilter[var3] = 0;
         }
      }

      iLoadingType = 0;
      if (var2) {
         iLoadingType = 31;
         bDLError = false;

         for(var3 = 0; var3 < 31; ++var3) {
            this.ChrSoundCount[var3] = 0;
            if (Create[var3] != -1 && !this.ChrGameData[var3].Init(var1, this.GetResName2(var1, this.IDList[var3], LoadData[var3]), 2, LoadFilter[var3])) {
               bDLError = true;
            }

            LoadFilter[var3] = 0;
         }

         this.SoundLoad(var1);
      }

   }*/

   void SetObj(GlobalWork var1, int var2, ObjReq var3) {
      if (var3 != null && var3.prio != var2) {
         var3.prio = var2;

         for(var2 = 0; var2 < var3.iLinkNum; ++var2) {
            if (var3.lnk[var2] != null) {
               var3.lnk[var2].prio = var3.prio;
            }
         }
      }

   }

   void SetString(GlobalWork var1, int var2, int var3, int var4, int var5, int var6, int var7, int var8, int var9, int var10, int var11, int var12, int var13) {
      int var15 = 0;
      int var18 = 255;
      int var19 = 255;
      int var17 = 255;
      int var16;
      int var10000;
      int var20;
      int var21;
      short var22;
      int var23;
      int var24;
      short[] var33;
      short var43;
      int var45;
      switch(var5) {
      case 0:
         var16 = 0;

         short var44;
         short var46;
         for(var15 = 0; var16 < var7; var15 += ((var44 & 255) << 8 | var46 & 255) + 2) {
            var33 = this.pGameData.piGameData;
            var21 = this.pGameData.piGameDataPos[var6];
            var10000 = this.pGameData.piGameDataXSize[var6];
            var44 = var33[var21 + 0 + var15];
            var33 = this.pGameData.piGameData;
            var45 = this.pGameData.piGameDataPos[var6];
            var10000 = this.pGameData.piGameDataXSize[var6];
            var46 = var33[var45 + 0 + var15 + 1];
            ++var16;
         }

         var33 = this.pGameData.piGameData;
         var16 = this.pGameData.piGameDataPos[var6];
         var10000 = this.pGameData.piGameDataXSize[var6];
         var44 = var33[var16 + 0 + var15];
         var33 = this.pGameData.piGameData;
         var16 = this.pGameData.piGameDataPos[var6];
         var10000 = this.pGameData.piGameDataXSize[var6];
         var23 = (var44 & 255) << 8 | var33[var16 + 0 + var15 + 1] & 255;
         var24 = var15 + 2;
         break;
      case 1:
         var16 = 0;

         for(var15 = 0; var16 < var7; ++var16) {
            var33 = this.ChrGameData[var2 + 6].piGameData;
            var21 = this.ChrGameData[var2 + 6].piGameDataPos[var6];
            var20 = this.ChrGameData[var2 + 6].piGameDataXSize[var6];
            var22 = var33[var21 + 0 + var15];
            var33 = this.ChrGameData[var2 + 6].piGameData;
            var21 = this.ChrGameData[var2 + 6].piGameDataPos[var6];
            var20 = this.ChrGameData[var2 + 6].piGameDataXSize[var6];
            var15 += ((var22 & 255) << 8 | var33[var21 + 0 + var15 + 1] & 255) + 2;
         }

         var33 = this.ChrGameData[var2 + 6].piGameData;
         var16 = this.ChrGameData[var2 + 6].piGameDataPos[var6];
         var7 = this.ChrGameData[var2 + 6].piGameDataXSize[var6];
         var43 = var33[var16 + 0 + var15];
         var33 = this.ChrGameData[var2 + 6].piGameData;
         var20 = this.ChrGameData[var2 + 6].piGameDataPos[var6];
         var7 = this.ChrGameData[var2 + 6].piGameDataXSize[var6];
         var23 = (var43 & 255) << 8 | var33[var20 + 0 + var15 + 1] & 255;
         var24 = var15 + 2;
         break;
      case 2:
         var16 = 0;

         for(var15 = 0; var16 < var7; ++var16) {
            var33 = this.pTextData.piGameData;
            var20 = this.pTextData.piGameDataPos[var6];
            var10000 = this.pTextData.piGameDataXSize[var6];
            var22 = var33[var20 + 0 + var15];
            var33 = this.pTextData.piGameData;
            var21 = this.pTextData.piGameDataPos[var6];
            var10000 = this.pTextData.piGameDataXSize[var6];
            var15 += ((var22 & 255) << 8 | var33[var21 + 0 + var15 + 1] & 255) + 2;
         }

         var33 = this.pTextData.piGameData;
         var16 = this.pTextData.piGameDataPos[var6];
         var10000 = this.pTextData.piGameDataXSize[var6];
         var43 = var33[var16 + 0 + var15];
         var33 = this.pTextData.piGameData;
         var20 = this.pTextData.piGameDataPos[var6];
         var10000 = this.pTextData.piGameDataXSize[var6];
         var23 = (var43 & 255) << 8 | var33[var20 + 0 + var15 + 1] & 255;
         var24 = var15 + 2;
         break;
      case 3:
         for(var16 = 0; var16 < var7; ++var16) {
            var33 = this.ChrGameData[var2 + 3].piGameData;
            var20 = this.ChrGameData[var2 + 3].piGameDataPos[var6];
            var21 = this.ChrGameData[var2 + 3].piGameDataXSize[var6];
            var22 = var33[var20 + 0 + var15];
            var33 = this.ChrGameData[var2 + 3].piGameData;
            var20 = this.ChrGameData[var2 + 3].piGameDataPos[var6];
            var21 = this.ChrGameData[var2 + 3].piGameDataXSize[var6];
            var15 += ((var22 & 255) << 8 | var33[var20 + 0 + var15 + 1] & 255) + 2;
         }

         var33 = this.ChrGameData[var2 + 3].piGameData;
         var16 = this.ChrGameData[var2 + 3].piGameDataPos[var6];
         var7 = this.ChrGameData[var2 + 3].piGameDataXSize[var6];
         short var40 = var33[var16 + 0 + var15];
         var33 = this.ChrGameData[var2 + 3].piGameData;
         var16 = this.ChrGameData[var2 + 3].piGameDataPos[var6];
         var20 = this.ChrGameData[var2 + 3].piGameDataXSize[var6];
         var23 = (var40 & 255) << 8 | var33[var16 + 0 + var15 + 1] & 255;
         var24 = var15 + 2;
         break;
      default:
         return;
      }

      if (var23 > 0) {
         switch(var5) {
         case 0:
            var33 = this.pGameData.piGameData;
            var2 = this.pGameData.piGameDataPos[var6];
            var10000 = this.pGameData.piGameDataXSize[var6];
            var16 = var2 + 0;
            break;
         case 1:
            var33 = this.ChrGameData[var2 + 6].piGameData;
            var5 = this.ChrGameData[var2 + 6].piGameDataPos[var6];
            var2 = this.ChrGameData[var2 + 6].piGameDataXSize[var6];
            var16 = var5 + 0;
            break;
         case 2:
            var33 = this.pTextData.piGameData;
            var2 = this.pTextData.piGameDataPos[var6];
            var10000 = this.pTextData.piGameDataXSize[var6];
            var16 = var2 + 0;
            break;
         case 3:
            var33 = this.ChrGameData[var2 + 3].piGameData;
            var5 = this.ChrGameData[var2 + 3].piGameDataPos[var6];
            var2 = this.ChrGameData[var2 + 3].piGameDataXSize[var6];
            var16 = var5 + 0;
            break;
         default:
            var33 = null;
            var16 = 0;
         }

         char[] var35 = new char[var23];
         int[] var34 = new int[]{0};
         char var31 = 0;
         int var25 = var11;
         var15 = 0;
         var11 = 0;
         var7 = var10;
         byte var37 = 0;
         var5 = 0;
         var2 = 0;

         while(true) {
            while(true) {
               while(var34[0] < var23) {
                  label193: {
                     char var14 = Utility.readChar(var33, var16 + var24, var34, var23);
                     int var26;
                     int var27;
                     int var28;
                     int var29;
                     int var30;
                     int var32;
                     byte var47;
                     switch(var37) {
                     case 0:
                        if (var14 == '_') {
                           if (var5 > 0) {
                              this.DrawText(var1, var4, var8, var9, new String(var35, 0, var5), var7, var25, var12, var18, var19, var17, var13);

                              for(var7 = 0; var7 < var5; ++var7) {
                                 var35[var7] = 0;
                              }
                           }

                           var25 += var12 + 2;
                           var7 = var10;
                           var5 = 0;
                           continue;
                        }

                        var29 = var7;
                        var28 = var18;
                        var27 = var19;
                        var26 = var17;
                        var20 = var15;
                        var21 = var11;
                        var47 = var37;
                        var32 = var5;
                        var30 = var2;
                        if (var14 == '#') {
                           var37 = 1;
                           continue;
                        }
                        break;
                     case 1:
                        var31 = var14;
                        var15 = 0;
                        var37 = 2;
                        var2 = 1;
                        continue;
                     case 2:
                        String var36;
                        if (var31 == 'h') {
                           if (var2 < 7) {
                              if (var14 >= '0' && var14 <= '9') {
                                 var15 = var15 << 4 | var14 - 48;
                                 ++var2;
                              } else if (var14 >= 'A' && var14 <= 'F') {
                                 var15 = var15 << 4 | var14 - 65 + 10;
                                 ++var2;
                              } else if (var14 >= 'a' && var14 <= 'f') {
                                 var15 = var15 << 4 | var14 - 97 + 10;
                                 ++var2;
                              } else {
                                 var2 = 7;
                              }
                           }

                           if (var2 != 8 && var34[0] < var23) {
                              if (var2 == 7) {
                                 var2 = 8;
                              }
                              continue;
                           }

                           var2 = var7;
                           if (var5 > 0) {
                              var36 = new String(var35, 0, var5);
                              this.DrawText(var1, var4, var8, var9, var36, var7, var25, var12, var18, var19, var17, var13);

                              for(var2 = 0; var2 < var5; ++var2) {
                                 var35[var2] = 0;
                              }

                              var2 = (int)((float)var7 + this.stringTexture[var4].textWidth(var36, var12));
                           }

                           var18 = var15 >> 16 & 255;
                           var19 = var15 >> 8 & 255;
                           var17 = var15 & 255;
                           if (var14 == '_') {
                              var25 += var12 + 2;
                              var7 = var10;
                              var37 = 0;
                              var5 = 0;
                              var2 = 0;
                           } else {
                              var35[0] = var14;
                              var37 = 0;
                              var5 = 1;
                              byte var49 = 0;
                              var7 = var2;
                              var2 = var49;
                           }
                           continue;
                        }

                        var20 = var15;
                        var21 = var2;
                        if (var14 >= '0') {
                           var20 = var15;
                           var21 = var2;
                           if (var14 <= '9') {
                              var20 = var15 * 10 + (var14 - 48);
                              if (var2 <= 0) {
                                 var21 = 1;
                              } else {
                                 var21 = var2 * 10;
                              }
                           }
                        }

                        if (var14 >= '0' && var14 <= '9' && var34[0] < var23) {
                           var15 = var21;
                           var21 = var5;
                           var5 = var11;
                           var2 = var20;
                           var11 = var21;
                           break label193;
                        }

                        if (var31 == 'c') {
                           var29 = var7;
                           if (var5 > 0) {
                              var36 = new String(var35, 0, var5);
                              this.DrawText(var1, var4, var8, var9, var36, var7, var25, var12, var18, var19, var17, var13);

                              for(var2 = 0; var2 < var5; ++var2) {
                                 var35[var2] = 0;
                              }

                              var29 = (int)((float)var7 + this.stringTexture[var4].textWidth(var36, var12));
                           }

                           var2 = 0;
                           var28 = this.TextColor[var20 * 3];
                           var27 = this.TextColor[var20 * 3 + 1];
                           var26 = this.TextColor[var20 * 3 + 2];
                           var45 = var21;
                           var6 = var11;
                        } else {
                           var29 = var7;
                           var28 = var18;
                           var27 = var19;
                           var26 = var17;
                           var6 = var11;
                           var2 = var5;
                           var45 = var21;
                           if (var31 == 'a') {
                              var6 = this.GetCardLevel(var1, var3);
                              var2 = var6;
                              if (var6 < 0) {
                                 var2 = 0;
                              }

                              short var39;
                              switch(var20) {
                              case 1:
                                 var2 = this.GetCardLevel(var1, var3);
                                 break;
                              case 2:
                                 var39 = this.pGameData.piGameData[this.pGameData.piGameDataPos[var3 + 170] + this.pGameData.piGameDataXSize[var3 + 170] * 48 + (var2 << 1) + 1];
                                 var2 = (short)(this.pGameData.piGameData[(var2 << 1) + this.pGameData.piGameDataPos[var3 + 170] + this.pGameData.piGameDataXSize[var3 + 170] * 48] & 255 | (var39 & 255) << 8);
                                 break;
                              case 3:
                                 var39 = this.pGameData.piGameData[this.pGameData.piGameDataPos[var3 + 170] + this.pGameData.piGameDataXSize[var3 + 170] * 50 + (var2 << 1) + 1];
                                 var2 = (short)(this.pGameData.piGameData[(var2 << 1) + this.pGameData.piGameDataPos[var3 + 170] + this.pGameData.piGameDataXSize[var3 + 170] * 50] & 255 | (var39 & 255) << 8);
                                 break;
                              case 4:
                                 var39 = this.pGameData.piGameData[this.pGameData.piGameDataPos[var3 + 170] + this.pGameData.piGameDataXSize[var3 + 170] * 52 + (var2 << 1) + 1];
                                 var2 = (short)(this.pGameData.piGameData[(var2 << 1) + this.pGameData.piGameDataPos[var3 + 170] + this.pGameData.piGameDataXSize[var3 + 170] * 52] & 255 | (var39 & 255) << 8);
                                 break;
                              default:
                                 var2 = var11;
                              }

                              if (var20 == 1 && var2 < 0) {
                                 var6 = var5 + 1;
                                 var35[var5] = '-';
                                 var11 = var6 + 1;
                                 var35[var6] = '-';
                                 var5 = var11 + 1;
                                 var35[var11] = '-';
                                 var29 = var7;
                                 var28 = var18;
                                 var27 = var19;
                                 var26 = var17;
                                 var6 = var2;
                                 var2 = var5;
                                 var45 = var21;
                              } else {
                                 var6 = 100000;
                                 boolean var42 = false;

                                 while(true) {
                                    if (var6 <= 0) {
                                       var45 = var6;
                                       var6 = var2;
                                       var2 = var5;
                                       var29 = var7;
                                       var28 = var18;
                                       var27 = var19;
                                       var26 = var17;
                                       break;
                                    }

                                    label183: {
                                       var21 = var2 / var6;
                                       if (var21 == 0 && !var42) {
                                          var11 = var5;
                                          if (var6 != 1) {
                                             break label183;
                                          }
                                       }

                                       var42 = true;
                                       var35[var5] = (char)(var21 + 48);
                                       var11 = var5 + 1;
                                    }

                                    var2 %= var6;
                                    var6 /= 10;
                                    var5 = var11;
                                 }
                              }
                           }
                        }

                        byte var41 = 0;
                        byte var48 = 0;
                        if (var14 >= '0' && var14 <= '9') {
                           var15 = var45;
                           var11 = var2;
                           var5 = var6;
                           var2 = var20;
                           var37 = var41;
                           var7 = var29;
                           var18 = var28;
                           var19 = var27;
                           var17 = var26;
                           break label193;
                        }

                        if (var14 == '_') {
                           if (var2 > 0) {
                              this.DrawText(var1, var4, var8, var9, new String(var35, 0, var2), var29, var25, var12, var28, var27, var26, var13);

                              for(var5 = 0; var5 < var2; ++var5) {
                                 var35[var5] = 0;
                              }
                           }

                           var25 += var12 + 2;
                           var7 = var10;
                           var5 = 0;
                           var18 = var28;
                           var19 = var27;
                           var17 = var26;
                           var15 = var20;
                           var11 = var6;
                           var37 = var48;
                           var2 = var45;
                           continue;
                        }

                        byte var38 = 0;
                        var30 = var45;
                        var32 = var2;
                        var47 = var38;
                        var21 = var6;
                        break;
                     default:
                        var21 = var5;
                        var5 = var11;
                        var20 = var15;
                        var15 = var2;
                        var11 = var21;
                        var2 = var20;
                        break label193;
                     }

                     var35[var32] = var14;
                     var15 = var30;
                     var11 = var32 + 1;
                     var37 = var47;
                     var5 = var21;
                     var2 = var20;
                     var7 = var29;
                     var18 = var28;
                     var19 = var27;
                     var17 = var26;
                  }

                  var21 = var5;
                  var5 = var11;
                  var20 = var15;
                  var15 = var2;
                  var11 = var21;
                  var2 = var20;
               }

               if (var5 > 0) {
                  this.DrawText(var1, var4, var8, var9, new String(var35, 0, var5), var7, var25, var12, var18, var19, var17, var13);
               }

               return;
            }
         }
      }
   }

   public int SmapDataCount(GlobalWork var1, int var2) {
      return 0;
   }

   public boolean SmapDataEnd(GlobalWork var1) {
      return true;
   }

   public int SmapDataError(GlobalWork var1) {
      return 0;
   }

   public boolean SmapDataInit(GlobalWork var1) {
      return false;
   }

   public int SmapDataNo(GlobalWork var1, int var2, int var3) {
      return -1;
   }

   public String SmapDataURL(GlobalWork var1, int var2, int var3) {
      return null;
   }

   public int SmapDataVersion(GlobalWork var1, int var2, int var3) {
      return 0;
   }

   void SoundLoad(GlobalWork var1) {
      SoundEffect.getInstance().releaseAudio();

      for(int var2 = 3; var2 <= 4; ++var2) {
         this.ChrSoundCount[var2] = this.ChrGameData[var2].getSoundCount();

         for(int var3 = 0; var3 < this.ChrGameData[var2].getSoundCount(); ++var3) {
            if (SoundEffect.getInstance().loadAudioTrack(var1.context, this.ChrGameData[var2].getSoundData(var3)) < 0) {
               SoundEffect.getInstance().releaseAudio();
               return;
            }
         }
      }

   }

   public void SpriteRun(ObjReq var1) {
      if (var1 != null) {
         int var2 = var1.acttype & -1044481;
         if (var1.iSpriteFlag != 0 && this.ChrGameData[var2].getSprite() != null) {
            this.ChrGameData[var2].getSprite().getData();
            if (var1.iSpriteStatus[18] == 0) {
               int[] var3 = var1.iSpriteStatus;
               int var10002 = var3[5]++;
               if (var1.iSpriteStatus[5] < var1.iSpriteStatus[2]) {
                  var3 = var1.iSpriteStatus;
                  var3[20] += var1.iSpriteStatus[23];
               } else if (var1.iSpriteStatus[16] == 0) {
                  var1.iSpriteStatus[18] = 1;
               } else {
                  var1.iSpriteStatus[5] = 0;
                  var1.iSpriteStatus[20] = var1.iSpriteStatus[19];
                  int[] var4 = var1.iSpriteStatus;
                  var10002 = var4[17]++;
               }
            }
         }
      }

   }

   public void SpriteSet(ObjReq var1, int var2) {
      if ((var1.acttype & 1044480) == 0) {
         int var3 = var1.acttype;
         if (this.ChrGameData[var3].getSprite() != null) {
            var1.iSpriteFlag = 1;
            byte[] var4 = this.ChrGameData[var3].getSprite().getData();
            var1.iSpriteStatus[1] = var2;
            var1.iSpriteStatus[19] = Utility.getPackPos(var4, var2, 0);
            var1.iSpriteStatus[21] = (short)(var4[var1.iSpriteStatus[19]] & 255 | (var4[var1.iSpriteStatus[19] + 1] & 255) << 8);
            var1.iSpriteStatus[3] = (short)(var4[var1.iSpriteStatus[19] + 2] & 255 | (var4[var1.iSpriteStatus[19] + 2 + 1] & 255) << 8);
            var1.iSpriteStatus[22] = (short)(var4[var1.iSpriteStatus[19] + 4] & 255 | (var4[var1.iSpriteStatus[19] + 4 + 1] & 255) << 8);
            var1.iSpriteStatus[4] = (short)(var4[var1.iSpriteStatus[19] + 6] & 255 | (var4[var1.iSpriteStatus[19] + 6 + 1] & 255) << 8);
            var1.iSpriteStatus[2] = (short)(var4[var1.iSpriteStatus[19] + 8] & 255 | (var4[var1.iSpriteStatus[19] + 8 + 1] & 255) << 8);
            int[] var5 = var1.iSpriteStatus;
            byte var6 = var4[var1.iSpriteStatus[19] + 10];
            var5[16] = (short)((var4[var1.iSpriteStatus[19] + 10 + 1] & 255) << 8 | var6 & 255);
            int[] var7 = var1.iSpriteStatus;
            var7[19] += 16;
            var1.iSpriteStatus[20] = var1.iSpriteStatus[19];
            var1.iSpriteStatus[18] = 0;
            var1.iSpriteStatus[17] = 0;
            var1.iSpriteStatus[5] = 0;
            var1.iSpriteStatus[23] = var1.iSpriteStatus[21] * var1.iSpriteStatus[3];
            if (var1.iSpriteStatus[2] <= 0) {
               var1.iSpriteStatus[18] = 1;
            }

            this.SpriteRun(var1);
         }
      }

   }

   public void StartPlayerAttack(GlobalWork var1) {
      int var4 = tcbNow._work[0];
      int var5 = 1 - var4;
      TCB var6 = tcbPlayer[var4];
      var6.wFlag &= -4098;
      if (CancelTime[var4] > 0) {
         var6 = tcbPlayer[var5];
         var6.iHitStop <<= 1;
         tcbNow.iHitStop = 0;
      }

      if (PlayerXPos[var4] != PlayerXPos[var5]) {
         ObjReq var11;
         if (PlayerXPos[var4] < PlayerXPos[var5]) {
            var11 = objExec;
            var11.wObjFlag &= -17;
         } else {
            var11 = objExec;
            var11.wObjFlag |= 16;
         }
      }

      this._SetObj(var1, (var4 << 2) + 150);
      PlayerAttack[var4] = 1;
      PlayerHitStop[var4] = 10;
      DamageHitBack[var4] = 0;
      GuardHitBack[var4] = 13;
      CancelTime[var4] = 0;
      DamageHitActNo[var5] = 0;
      PlayerSearch[var4] = false;
      SpecialBulletNumber[var4] = 0;
      tcbNow.iHitStop = 0;
      int var3 = SpecialType[var4];
      SpecialKind[var4] = (short)(this.ChrGameData[var4 + 3].piGameData[this.ChrGameData[var4 + 3].piGameDataPos[4] + (var3 << 1) * this.ChrGameData[var4 + 3].piGameDataXSize[4] + 1] << 8 & '\uff00' | this.ChrGameData[var4 + 3].piGameData[this.ChrGameData[var4 + 3].piGameDataPos[4] + (var3 << 1) * this.ChrGameData[var4 + 3].piGameDataXSize[4]]);
      short var2 = (short)(this.ChrGameData[var4 + 3].piGameData[this.ChrGameData[var4 + 3].piGameDataPos[4] + (var3 << 1) * this.ChrGameData[var4 + 3].piGameDataXSize[4] + 2 + 1] << 8 & '\uff00' | this.ChrGameData[var4 + 3].piGameData[this.ChrGameData[var4 + 3].piGameDataPos[4] + (var3 << 1) * this.ChrGameData[var4 + 3].piGameDataXSize[4] + 2]);
      if (SpecialType[var4] == 14 || SpecialType[var4] == 15) {
         AngryOn[var4] = true;
      }

      if (objExec.ano >= 40 && objExec.ano != 89 && objExec.ano != 80 && objExec.ano < 93 && var2 >= 40 && (SpecialType[var4] < 9 || SpecialType[var4] > 12)) {
         var6 = this._TaskMake(var1, 965, 13598);
         var6._work[0] = 8;
         var6._work[3] = PlayerXPos[var4];
         var6._work[4] = PlayerYPos[var4];
         var6._work[5] = 0;
      }

      objExec.ano = 0;
      this._SetAct(var1, objExec.acttype, var2);
      byte var9;
      if (PlayerYPos[var4] >= PlayerYPos[var5] + 3342336) {
         var9 = 17;
      } else if (PlayerYPos[var4] <= PlayerYPos[var5] - 2424832) {
         var9 = 18;
      } else {
         var9 = 2;
      }

      int[] var7 = BulletAction[var4];
      short var10 = this.ChrGameData[var4 + 3].piGameData[this.ChrGameData[var4 + 3].piGameDataPos[4] + (var3 << 1) * this.ChrGameData[var4 + 3].piGameDataXSize[4] + (var9 << 1) + 1];
      var7[0] = (short)(this.ChrGameData[var4 + 3].piGameData[(var9 << 1) + this.ChrGameData[var4 + 3].piGameDataPos[4] + (var3 << 1) * this.ChrGameData[var4 + 3].piGameDataXSize[4]] | var10 << 8 & '\uff00');
      int[] var12 = BulletAction[var4];
      var2 = this.ChrGameData[var4 + 3].piGameData[this.ChrGameData[var4 + 3].piGameDataPos[4] + (var3 << 1) * this.ChrGameData[var4 + 3].piGameDataXSize[4] + 6 + 1];
      short[] var8 = this.ChrGameData[var4 + 3].piGameData;
      var5 = this.ChrGameData[var4 + 3].piGameDataPos[4];
      var12[1] = (short)(var8[this.ChrGameData[var4 + 3].piGameDataXSize[4] * (var3 << 1) + var5 + 6] | var2 << 8 & '\uff00');
   }

   void SwapGameData(GlobalWork var1, int var2, int var3) {
      GameData var6 = this.ChrGameData[var2];
      GameData[] var5 = this.ChrGameData;
      var5[var2] = var5[var3];
      this.ChrGameData[var3] = var6;
      int var4 = LoadData[var2];
      int[] var7 = LoadData;
      var7[var2] = var7[var3];
      LoadData[var3] = var4;
      var4 = CreatedAct[var2];
      var7 = CreatedAct;
      var7[var2] = var7[var3];
      CreatedAct[var3] = var4;
      var4 = Create[var2];
      var7 = Create;
      var7[var2] = var7[var3];
      Create[var3] = var4;
   }

   boolean TapGuradCnacelCheck(GlobalWork var1, int var2, int var3, int var4) {
      boolean var5;
      if (iControlType[var2] == 2) {
         var3 -= 50;
         var4 -= 50;
         if (TapXBT[var2] > var3 && TapXBT[var2] < var3 + 100 && TapYBT[var2] > var4 && TapYBT[var2] < var4 + 100 && (var2 == 0 || iPlayMode == 8)) {
            var5 = true;
            return var5;
         }
      }

      var5 = false;
      return var5;
   }

   void TextGDTString(GlobalWork var1, int var2, int var3, int var4, int var5, int var6, int var7, int var8, int var9) {
      this.TextGDTStringAlpha(var1, var2, var3, var4, var5, var6, var7, var8, var9, 0);
   }

   void TextGDTStringAlpha(GlobalWork var1, int var2, int var3, int var4, int var5, int var6, int var7, int var8, int var9, int var10) {
      this.SetString(var1, 0, 0, var2, 2, var3, var4, var5, var6, var7, var8, var9, var10);
   }

   void Voice(GlobalWork var1, int var2, int var3, int var4) {
      if (var2 != 0) {
         if (var3 == 1 && 80 <= var4) {
            var2 = var4 + this.ChrSoundCount[3];
         } else {
            var2 = var4;
            if (80 > var4) {
               var2 = var4 - 1;
            }
         }

         iReqSENo = var2;
         this.PushSE(var1, var2);
      } else if (this.ChrGameData[var3 + 3].piGameData[this.ChrGameData[var3 + 3].piGameDataPos[36] + this.ChrGameData[var3 + 3].piGameDataXSize[36] * var4] > 0) {
         short var5 = this.ChrGameData[var3 + 3].piGameData[this.ChrGameData[var3 + 3].piGameDataPos[36] + this.ChrGameData[var3 + 3].piGameDataXSize[36] * var4];
         if (var3 == 1 && 80 <= var5) {
            var2 = var5 + this.ChrSoundCount[3];
         } else {
            var2 = var5;
            if (80 > var5) {
               var2 = var5 - 1;
            }
         }

         iReqSENo = var2;
         this.PushSE(var1, var2);
      }

   }

   void WorkInitialize(GlobalWork var1) {
      iFade = 0;
      bClrBack = true;
      iClrR = 0;
      iClrG = 0;
      iClrB = 0;
      SoftKey[0] = -1;
      SoftKey[1] = -1;
      SetSoftKey[0] = -1;
      SetSoftKey[1] = -1;
      iSystemFix = 0;
      iSkipFrame = 1;
   }

   void _ActReq(GlobalWork var1) {
      ObjReq var3 = tcbNow.obj;
      this._ActReqMain(var1, var3);

      for(int var2 = 0; var2 < 13; ++var2) {
         if (var3.lnk[var2] != null) {
            this._ActReqMain(var1, var3.lnk[var2]);
         }
      }

   }

   public void _FILELoad(GlobalWork var1) {
      ConfigDataInit = true;

      boolean var10001;
      byte[] var4;
      try {
         var4 = Utility.readDataFile(var1.context, "save.bin");
      } catch (Exception var3) {
         var10001 = false;
         return;
      }

      if (var4 != null) {
         try {
            System.arraycopy(var4, 0, ConfigData, 0, var4.length);
            ConfigDataInit = false;
         } catch (Exception var2) {
            var10001 = false;
         }
      }

   }

   public void _FILESave(GlobalWork var1) {
      Utility.writeDataFile(var1.context, "save.bin", ConfigData, false);
   }

   public void _FILESaveLen(GlobalWork var1, int var2, int var3) {
      Utility.writeDataFile("save.bin", ConfigData, var2, var3, var2, false);
   }

   void _LinkAdd(GlobalWork var1, int var2, int var3, int var4) {
      ObjReq var6 = tcbNow.obj;
      if (var6.iLinkNum < 13) {
         int var5 = var6.iLinkNum;
         ObjReq var7 = this.GetNewObj(var1);
         var6.lnk[var5] = var7;
         if (var7 != null) {
            ++var6.iLinkNum;
            var6.lnk[var5].acttype = var6.acttype;
            var6.lnk[var5].prio = var6.prio;
            var6.lnk[var5].ano = var2;
            var6.lnk[var5].apt = 0;
            var6.lnk[var5].pat = 0;
            var6.lnk[var5].x = var3;
            var6.lnk[var5].y = var4;
            var6.lnk[var5].parent = var6;
            var6.lnk[var5].time = 0;
            if ((var6.acttype & 1044480) == 0) {
               short var11 = (short)((this.ChrGameData[var6.acttype].getData(3)[5] & 255) << 8 | this.ChrGameData[var6.acttype].getData(3)[4] & 255);
               short var8 = (short)((this.ChrGameData[var6.acttype].getData(3)[7] & 255) << 8 | this.ChrGameData[var6.acttype].getData(3)[6] & 255);
               byte var9 = this.ChrGameData[var6.acttype].getData(3)[(var6.lnk[var5].ano << 1) + var11 + 1];
               short var10 = (short)(this.ChrGameData[var6.acttype].getData(3)[var11 + (var6.lnk[var5].ano << 1)] & 255 | (var9 & 255) << 8);
               if (var10 != -1) {
                  var2 = (var10 << 2) + var8;
                  byte var12 = this.ChrGameData[var6.acttype].getData(3)[var2];
                  ++var2;
                  var6.lnk[var5].mpt = this.ChrGameData[var6.acttype].getData(3)[var2];
                  ++var2;
                  if ((var12 & 4) != 0) {
                     var6.lnk[var5].iActPrio = this.ChrGameData[var6.acttype].getData(3)[var2];
                     ++var2;
                  } else {
                     var6.lnk[var5].iActPrio = 0;
                  }

                  var3 = var2;
                  if ((var12 & 2) != 0) {
                     var3 = var2 + this.ChrGameData[var6.acttype].getData(3)[var2] * 6 + 1;
                  }

                  var6.lnk[var5].apt = var3;
                  var6.lnk[var5].prio = var6.prio;
                  var7 = var6.lnk[var5];
                  var7.wObjFlag |= var6.wObjFlag;
                  var6.lnk[var5].wActFlag = 0;
                  this._ActReqMain(var1, var6.lnk[var5]);
               }
            }
         }
      }

   }

   void _SetObj(GlobalWork var1, int var2) {
      this.SetObj(var1, var2, tcbNow.obj);
   }

   void _SetObjFlag(GlobalWork var1, ObjReq var2, int var3, boolean var4) {
      byte var6 = 0;
      int var5 = 0;
      ObjReq var7;
      if (var4) {
         for(var2.wObjFlag |= var3; var5 < var2.iLinkNum; ++var5) {
            if (var2.lnk[var5] != null) {
               var7 = var2.lnk[var5];
               var7.wObjFlag |= var3;
            }
         }
      } else {
         var2.wObjFlag &= ~var3;

         for(var5 = var6; var5 < var2.iLinkNum; ++var5) {
            if (var2.lnk[var5] != null) {
               var7 = var2.lnk[var5];
               var7.wObjFlag &= ~var3;
            }
         }
      }

   }

   void _SetSize(GlobalWork var1, int var2, int var3, int var4, int var5) {
      ObjReq var6 = tcbNow.obj;
      var6.x = var2;
      var6.y = var3;
      var6.ox = var4;
      var6.oy = var5;
   }

   void _SetXY(GlobalWork var1, int var2, int var3) {
      ObjReq var5 = tcbNow.obj;
      var5.x = var2;
      var5.y = var3;

      for(int var4 = 0; var4 < var5.iLinkNum; ++var4) {
         if (var5.lnk[var4] != null) {
            var5.lnk[var4].x = var2;
            var5.lnk[var4].y = var3;
         }
      }

   }

   void _SetXYObj(GlobalWork var1, ObjReq var2, int var3, int var4) {
      var2.x = var3;
      var2.y = var4;
   }

   void _TFlag(GlobalWork var1, int var2, int var3, int var4) {
      TCB var6 = tcbHead;

      while(var6.next != null) {
         TCB var5 = var6.next;
         var6 = var5;
         if (var5.prio >= var2) {
            var6 = var5;
            if (var5.prio <= var3) {
               var5.wFlag = var4;
               var6 = var5;
            }
         }
      }

   }

   void _TKill(GlobalWork var1) {
      tcbNow.act = false;
      if (tcbNow.obj != null) {
         this._KillObj(var1, tcbNow.obj);
         tcbNow.obj = null;
      }

   }

   void _TKilx(GlobalWork var1, int var2, int var3) {
      TCB var4 = tcbHead;

      while(var4.next != null) {
         TCB var5 = var4.next;
         var4 = var5;
         if (var5.prio >= var2) {
            var4 = var5;
            if (var5.prio <= var3) {
               var5.act = false;
               var4 = var5;
               if (var5.obj != null) {
                  this._KillObj(var1, var5.obj);
                  var5.obj = null;
                  var4 = var5;
               }
            }
         }
      }

   }

   void _TLoop(GlobalWork var1, int var2, int var3) {
      if (tcbNow.lp == 0) {
         tcbNow.lp = var2;
      } else {
         TCB var4 = tcbNow;
         --var4.lp;
         if (tcbNow.lp == 0) {
            tcbNow.md = var3;
         }
      }

   }

   TCB _TaskMake(GlobalWork var1, int var2, int var3) {
      TCB var4 = tcbStock;
      tcbStock = tcbStock.next;
      var4.prio = var3;
      var4.act = true;
      var4.md = var2;
      var4.next = null;
      var4.lp = 0;
      var4.obj = null;
      var4.iHitStop = 0;
      var4.wFlag = 0;

      TCB var5;
      for(var5 = tcbHead; var5.next != null && var5.next.prio <= var3; var5 = var5.next) {
      }

      var4.next = var5.next;
      var5.next = var4;
      return var4;
   }

   boolean cardlistData(GlobalWork var1, String var2) {
      boolean var7 = true;
      iCardCountSv = 0;

      boolean var6;
      label34: {
         boolean var10001;
         String[] var10;
         try {
            var10 = var2.split("\r\n");
         } catch (Exception var9) {
            var10001 = false;
            break label34;
         }

         int var3 = 1;

         while(true) {
            var6 = var7;

            try {
               if (var3 >= var10.length) {
                  return var6;
               }

               String[] var11 = var10[var3].split(",");
               int var5 = Integer.parseInt(var11[0]);
               int var4 = Integer.parseInt(var11[1]);
               bCardVersionSv[iCardCountSv] = (byte)var5;
               bCardNoSv[iCardCountSv] = (byte)var4;
               ++iCardCountSv;
            } catch (Exception var8) {
               var10001 = false;
               break;
            }

            ++var3;
         }
      }

      var6 = false;
      return var6;
   }

   boolean charlistData(GlobalWork var1, String var2) {
      boolean var7 = true;
      iCharCountSv = 0;

      boolean var6;
      label34: {
         boolean var10001;
         String[] var10;
         try {
            var10 = var2.split("\r\n");
         } catch (Exception var9) {
            var10001 = false;
            break label34;
         }

         int var3 = 1;

         while(true) {
            var6 = var7;

            try {
               if (var3 >= var10.length) {
                  return var6;
               }

               String[] var11 = var10[var3].split(",");
               int var5 = Integer.parseInt(var11[0]);
               int var4 = Integer.parseInt(var11[1]);
               bCharVersionSv[iCharCountSv] = (byte)var5;
               bCharNoSv[iCharCountSv] = (byte)var4;
               ++iCharCountSv;
            } catch (Exception var8) {
               var10001 = false;
               break;
            }

            ++var3;
         }
      }

      var6 = false;
      return var6;
   }

   boolean checkNewsDate(GlobalWork var1, int var2, int var3) {
      boolean var4 = this.newsdata[var2].checkDate(var3);
      if (var4) {
         this.DL_SetURL(var1, this.newsdata[var2].getDataURL());
      }

      return var4;
   }

   public long genrand_int32(GlobalWork var1) {
      long[] var6 = new long[]{0L, 2567483615L};
      int var2;
      long var4;
      long[] var7;
      if (mti >= 624) {
         if (mti == 625) {
            this.init_genrand(var1, 5489L);
         }

         var2 = 0;

         while(true) {
            int var3 = var2;
            if (var2 >= 227) {
               while(var3 < 623) {
                  var4 = mt[var3] & 2147483648L | mt[var3 + 1] & 2147483647L;
                  var7 = mt;
                  var7[var3] = var4 >> 1 ^ var7[var3 - 227] ^ var6[(int)var4 & 1];
                  ++var3;
               }

               var4 = mt[623] & 2147483648L | mt[0] & 2147483647L;
               mt[623] = var4 >> 1 ^ mt[396] ^ var6[(int)var4 & 1];
               mti = 0;
               break;
            }

            var4 = mt[var2] & 2147483648L | mt[var2 + 1] & 2147483647L;
            var7 = mt;
            var7[var2] = var4 >> 1 ^ var7[var2 + 397] ^ var6[(int)var4 & 1];
            ++var2;
         }
      }

      var7 = mt;
      var2 = mti++;
      var4 = var7[var2];
      var4 ^= var4 >> 11;
      var4 ^= var4 << 7 & 2636928640L;
      var4 ^= var4 << 15 & 4022730752L;
      return var4 ^ var4 >> 18;
   }

   int getAngleKey(GlobalWork var1, int var2, int var3, int var4, int var5) {
      byte var6 = 0;
      var2 = (int)(Math.atan2((double)(var3 - var5), (double)(var2 - var4)) * 180.0D / 3.141592653589793D) + 90;
      var4 = var2;
      if (var2 < 0) {
         var4 = var2 + 360;
      }

      byte var7 = var6;
      if (var4 > 22) {
         var7 = var6;
         if (var4 < 157) {
            var7 = 8;
         }
      }

      var2 = var7;
      if (var4 > 112) {
         var2 = var7;
         if (var4 < 247) {
            var2 = var7 | 2;
         }
      }

      var3 = var2;
      if (var4 > 202) {
         var3 = var2;
         if (var4 < 337) {
            var3 = var2 | 4;
         }
      }

      if (var4 <= 292) {
         var2 = var3;
         if (var4 >= 67) {
            return var2;
         }
      }

      var2 = var3 | 1;
      return var2;
   }

   int getNewsCount(GlobalWork var1) {
      int var2;
      if (this.newsdata == null) {
         var2 = 0;
      } else {
         var2 = this.newsDataCount;
      }

      return var2;
   }

   public String gub(int var1) {
      return "utf-8";
   }

   public void init_by_array(GlobalWork var1, int var2) {
      this.init_genrand(var1, 19650218L);
      int var3;
      if (624 > var2) {
         var3 = 624;
      } else {
         var3 = var2;
      }

      int var4 = 0;
      byte var6 = 1;
      int var5 = var3;

      long[] var8;
      for(var3 = var6; var5 != 0; --var5) {
         var8 = mt;
         var8[var3] = (var8[var3] ^ (mt[var3 - 1] ^ mt[var3 - 1] >> 30) * 1664525L) + InitMtiKey[var4] + (long)var4;
         var8 = mt;
         var8[var3] &= 4294967295L;
         int var7 = var3 + 1;
         int var10 = var4 + 1;
         var3 = var7;
         if (var7 >= 624) {
            mt[0] = mt[623];
            var3 = 1;
         }

         var4 = var10;
         if (var10 >= var2) {
            var4 = 0;
         }
      }

      short var9 = 623;
      var2 = var3;

      for(var3 = var9; var3 != 0; --var3) {
         var8 = mt;
         var8[var2] = (var8[var2] ^ (mt[var2 - 1] ^ mt[var2 - 1] >> 30) * 1566083941L) - (long)var2;
         var8 = mt;
         var8[var2] &= 4294967295L;
         var4 = var2 + 1;
         var2 = var4;
         if (var4 >= 624) {
            mt[0] = mt[623];
            var2 = 1;
         }
      }

      mt[0] = 2147483648L;
   }

   public void init_genrand(GlobalWork var1, long var2) {
      mt[0] = -1L & var2;

      for(mti = 1; mti < 624; ++mti) {
         mt[mti] = 1812433253L * (mt[mti - 1] ^ mt[mti - 1] >> 30) + (long)mti;
         int var4 = mti;
         long[] var5 = mt;
         var5[var4] &= 4294967295L;
      }

   }

   int isMission(GlobalWork var1) {
      return iMissionClear;
   }

   boolean newsData(GlobalWork var1, byte[] var2, int var3) {
      boolean var4 = false;
      iCharCountSv = 0;
      this.newsdata = null;

      boolean var10001;
      String[] var11;
      try {
         String var9 = new String(var2, "utf-8");
         var11 = var9.split("\r\n");
         this.newsdata = new NewsData[var11.length];
      } catch (Exception var8) {
         var10001 = false;
         return var4;
      }

      var3 = 0;

      while(true) {
         label47: {
            NewsData var5;
            NewsData[] var10;
            try {
               if (var3 >= var11.length) {
                  break;
               }

               if (!var11[var3].startsWith("http")) {
                  break label47;
               }

               var10 = this.newsdata;
               var5 = new NewsData(var11[var3]);
            } catch (Exception var7) {
               var10001 = false;
               return var4;
            }

            var10[var3] = var5;

            try {
               ++this.newsDataCount;
            } catch (Exception var6) {
               var10001 = false;
               return var4;
            }
         }

         ++var3;
      }

      var4 = true;
      return var4;
   }

   boolean pack_unpack(GlobalWork var1, byte[] var2, int var3, int var4, int var5) {
      boolean var12;
      if (var2 == null) {
         var12 = false;
      } else {
         int var6 = (var2[0] & 255) + ((var2[1] & 255) << 8);
         var3 = 0;

         while(true) {
            if (var3 >= var6) {
               var12 = true;
               break;
            }

            int var11 = (var3 << 4) + 2;
            int var7 = (var2[var11 + 4] & 255) + ((var2[var11 + 5] & 255) << 8) + ((var2[var11 + 6] & 255) << 16) + ((var2[var11 + 7] & 255) << 24);
            byte var10 = var2[var11];
            byte var8 = var2[var11 + 1];
            byte var9 = var2[var11 + 2];
            int var13 = (var6 << 4) + 2 + ((var2[var11 + 3] & 255) << 24) + (var10 & 255) + ((var8 & 255) << 8) + ((var9 & 255) << 16);
            label33:
            switch(var4) {
            case 0:
               switch(var3) {
               case 0:
                  Utility.deleteFile(var1.context, this.strDataFolder2[6] + Utility.InttoString(2, var5) + ".pac");
                  if (!Utility.writeDataFile(this.strDataFolder2[6] + Utility.InttoString(2, var5) + ".pac", var2, var13, var7, 0, false)) {
                     var12 = false;
                     return var12;
                  }
                  break label33;
               case 1:
                  Utility.deleteFile(var1.context, this.strDataFolder2[7] + Utility.InttoString(2, var5) + ".pac");
                  if (!Utility.writeDataFile(this.strDataFolder2[7] + Utility.InttoString(2, var5) + ".pac", var2, var13, var7, 0, false)) {
                     var12 = false;
                     return var12;
                  }
                  break label33;
               case 2:
                  Utility.deleteFile(var1.context, this.strDataFolder2[8] + Utility.InttoString(42, var5) + ".pac");
                  if (!Utility.writeDataFile(this.strDataFolder2[8] + Utility.InttoString(4, var5) + ".pac", var2, var13, var7, 0, false)) {
                     var12 = false;
                     return var12;
                  }
               default:
                  break label33;
               }
            case 1:
               int var14 = var5 * var6 + 1 + var3;
               Utility.deleteFile(var1.context, this.strDataFolder2[16] + Utility.InttoString(3, var14) + ".pac");
               if (!Utility.writeDataFile(this.strDataFolder2[16] + Utility.InttoString(3, var14) + ".pac", var2, var13, var7, 0, false)) {
                  var12 = false;
                  return var12;
               }

               this.SetCardVersion(var1, var14, bCardVersionSv[0]);
            }

            ++var3;
         }
      }

      return var12;
   }

   public void resumeBGM(GlobalWork var1) {
      this.PlayBGM(var1, iPlayBGMNo, bBGMPlayLoop);
   }

   long sqrt2(long var1) {
      long var3 = 0L;
      if (var1 == 0L) {
         var1 = var3;
      } else {
         var3 = var1;

         while(true) {
            if (var3 == 0L) {
               var1 = var3;
               break;
            }

            long var5 = var1 / var3 + var3 >> 1;
            if (var5 >= var3) {
               var1 = var3;
               break;
            }

            var3 = var5;
         }
      }

      return var1;
   }

   public void suspendBGM() {
      SoundEffect.getInstance().stopBgm();
   }

   static class LogBuilder {
      boolean cancel;
      StringBuffer datas;
      StringBuffer detail;
      String name;

      private LogBuilder() {
         this.detail = new StringBuffer();
         this.datas = new StringBuffer();
         this.cancel = false;
      }

      // $FF: synthetic method
      LogBuilder(Object var1) {
         this();
      }

      public void init(String var1) {
         this.cancel = false;
         this.name = var1;
         this.detail.setLength(0);
         this.datas.setLength(0);
      }

      public void putLog(String var1, byte... var2) {
         if (!this.cancel) {
            this.detail.append(var1).append(" len:").append(var2.length).append("\n");
            int var4 = var2.length;

            for(int var3 = 0; var3 < var4; ++var3) {
               byte var5 = var2[var3];
               this.datas.append(String.format("%02X", var5 & 255));
            }
         }

      }

      public void shoe() {
         if (!this.cancel) {
            Log.e(this.name, this.detail.toString());
            Log.e(this.name, this.datas.toString());
         }

      }
   }
}
