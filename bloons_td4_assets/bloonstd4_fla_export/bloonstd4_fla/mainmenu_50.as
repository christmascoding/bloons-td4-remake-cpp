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
   
   public dynamic class mainmenu_50 extends MovieClip
   {
      
      public var challengetab:MovieClip;
      
      public var extrastab:MovieClip;
      
      public var mainmenubtn:SimpleButton;
      
      public var normaltab:MovieClip;
      
      public var premiumtab:MovieClip;
      
      public var i:int;
      
      public function mainmenu_50()
      {
         super();
      }
      
      public function gotoMainMenu(param1:Event) : *
      {
         parent.yesimsure();
      }
      
      public function gotoPrem(param1:Event) : *
      {
         this.normaltab.visible = false;
         this.premiumtab.visible = true;
         this.extrastab.visible = false;
         this.challengetab.visible = false;
      }
      
      public function gotoNorm(param1:Event) : *
      {
         this.normaltab.visible = true;
         this.premiumtab.visible = false;
         this.extrastab.visible = false;
         this.challengetab.visible = false;
      }
      
      public function gotoExtras(param1:Event) : *
      {
         this.normaltab.visible = false;
         this.premiumtab.visible = false;
         this.extrastab.visible = true;
         this.challengetab.visible = false;
      }
      
      public function gotoChall(param1:Event) : *
      {
         this.normaltab.visible = false;
         this.premiumtab.visible = false;
         this.extrastab.visible = false;
         this.challengetab.visible = true;
      }
      
      public function challengeClickHandler(param1:MouseEvent) : *
      {
         var _loc2_:int = int(param1.target.name.substr(9));
         this.doSetChallenge(_loc2_);
      }
      
      public function clickHandler(param1:MouseEvent) : *
      {
         var _loc2_:int = int(param1.target.name.substr(11));
         this.doSetTrack(_loc2_);
      }
      
      public function doSetChallenge(param1:int) : *
      {
         parent.setChallenge(param1);
         visible = false;
         parent.chooseDiffBox.visible = false;
      }
      
      public function doSetTrack(param1:int) : *
      {
         parent.setTrack(param1);
         visible = false;
         parent.chooseDiffBox.visible = true;
         parent.chooseDiffBox.updateOptions();
         if(parent.userProfile.data.userRank)
         {
            parent.output.myrank_txt.text = parent.userProfile.data.userRank;
         }
         else
         {
            parent.output.myrank_txt.text = "1";
         }
      }
   }
}

