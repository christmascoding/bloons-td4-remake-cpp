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
   
   public dynamic class losescreen_565 extends MovieClip
   {
      
      public var submitroundbtn:SimpleButton;
      
      public var submitrankbtn:SimpleButton;
      
      public var roundnum_txt:TextField;
      
      public var menubtn:SimpleButton;
      
      public var rank_txt:TextField;
      
      public var booster_ad:MovieClip;
      
      public function losescreen_565()
      {
         super();
      }
      
      public function buyBoosterClick(param1:Event) : *
      {
         parent.parent.clickedBoosterAd(this.booster_ad.currentFrame);
      }
      
      public function clickMenuBtn(param1:Event) : *
      {
         parent.play();
      }
      
      public function clickSubmitBtn(param1:Event) : *
      {
         parent.parent.submitRank();
      }
      
      public function clickRankBtn(param1:Event) : *
      {
         parent.parent.submitRound();
      }
   }
}

