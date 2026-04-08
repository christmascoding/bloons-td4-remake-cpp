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
   import mochi.as3.*;
   
   public dynamic class collectupgradeinner_128 extends MovieClip
   {
      
      public var newrank_txt:TextField;
      
      public var collectUnlockbtn:SimpleButton;
      
      public var tower:MovieClip;
      
      public var pulse_mc:MovieClip;
      
      public var shoutbtn:SimpleButton;
      
      public var buymaxrank_btn:SimpleButton;
      
      public function collectupgradeinner_128()
      {
         super();
      }
      
      public function collectUnlockClick(param1:Event) : *
      {
         this.pulse_mc.visible = false;
         this.tower.play();
         parent.parent.collectUnlockSnd.play();
      }
      
      public function buymaxrankClick(param1:Event) : *
      {
         parent.parent.showItemStore("maxrank");
      }
      
      public function clickedShout(param1:Event) : *
      {
         MochiSocial.postToStream({
            "title":"Reached Rank " + parent.parent.userProfile.data.userRank,
            "message":"I went up a rank in Bloons Tower Defense 4 and unlocked more cool stuff!"
         });
      }
   }
}

