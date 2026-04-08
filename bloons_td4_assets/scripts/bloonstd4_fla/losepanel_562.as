package bloonstd4_fla
{
   import flash.accessibility.*;
   import flash.display.*;
   import flash.errors.*;
   import flash.events.*;
   import flash.external.*;
   import flash.filters.*;
   import flash.geom.*;
   import flash.media.*;
   import flash.net.*;
   import flash.system.*;
   import flash.text.*;
   import flash.text.ime.*;
   import flash.ui.*;
   import flash.utils.*;
   
   [Embed(source="/_assets/assets.swf", symbol="symbol2137")]
   public dynamic class losepanel_562 extends MovieClip
   {
      
      public var losescreen:MovieClip;
      
      public var greyout:SimpleButton;
      
      public var rndnum:int;
      
      public function losepanel_562()
      {
         super();
         addFrameScript(0,this.frame1,1,this.frame2,87,this.frame88,88,this.frame89);
      }
      
      internal function frame1() : *
      {
         stop();
         visible = false;
      }
      
      internal function frame2() : *
      {
         visible = true;
      }
      
      internal function frame88() : *
      {
         stop();
         if(!parent.hasBooster)
         {
            this.losescreen.gotoAndStop(2);
            this.rndnum = 3;
            if(parent.userProfile.data.userRank >= 16)
            {
               this.rndnum = 8;
            }
            this.losescreen.booster_ad.gotoAndStop(Helpers.random(this.rndnum));
         }
         if(parent.gameMode == "apopalypsemode")
         {
            this.losescreen.roundnum_txt.text = parent.apopWave.toString();
         }
         else
         {
            this.losescreen.roundnum_txt.text = parent.curLevel.value.toString();
         }
         this.losescreen.rank_txt.text = parent.userProfile.data.userRank;
      }
      
      internal function frame89() : *
      {
         parent.endLoseGame();
         visible = false;
      }
   }
}

