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
   
   [Embed(source="/_assets/assets.swf", symbol="symbol1349")]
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
         addFrameScript(0,this.frame1,1,this.frame2,2,this.frame3,3,this.frame4,4,this.frame5,5,this.frame6,6,this.frame7,7,this.frame8,8,this.frame9,9,this.frame10,10,this.frame11,11,this.frame12,12,this.frame13,13,this.frame14,14,this.frame15,15,this.frame16,16,this.frame17,17,this.frame18,18,this.frame19,19,this.frame20,20,this.frame21,21,this.frame22,22,this.frame23,23,this.frame24,24,this.frame25,25,this.frame26,26,this.frame27,27,this.frame28,28,this.frame29,29,this.frame30,30,this.frame31,31,this.frame32,32,this.frame33);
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
      
      internal function frame1() : *
      {
         this.collectUnlockbtn.addEventListener(MouseEvent.CLICK,this.collectUnlockClick);
         this.buymaxrank_btn.addEventListener(MouseEvent.CLICK,this.buymaxrankClick);
         this.newrank_txt.text = parent.parent.userProfile.data.userRank.toString();
         this.shoutbtn.addEventListener(MouseEvent.CLICK,this.clickedShout);
         stop();
      }
      
      internal function frame2() : *
      {
         stop();
         this.buymaxrank_btn.visible = false;
      }
      
      internal function frame3() : *
      {
         stop();
         this.buymaxrank_btn.visible = true;
      }
      
      internal function frame4() : *
      {
         stop();
         this.buymaxrank_btn.visible = true;
      }
      
      internal function frame5() : *
      {
         stop();
      }
      
      internal function frame6() : *
      {
         stop();
      }
      
      internal function frame7() : *
      {
         stop();
      }
      
      internal function frame8() : *
      {
         stop();
      }
      
      internal function frame9() : *
      {
         stop();
      }
      
      internal function frame10() : *
      {
         stop();
      }
      
      internal function frame11() : *
      {
         stop();
      }
      
      internal function frame12() : *
      {
         stop();
      }
      
      internal function frame13() : *
      {
         stop();
      }
      
      internal function frame14() : *
      {
         stop();
      }
      
      internal function frame15() : *
      {
         stop();
      }
      
      internal function frame16() : *
      {
         stop();
      }
      
      internal function frame17() : *
      {
         stop();
      }
      
      internal function frame18() : *
      {
         stop();
      }
      
      internal function frame19() : *
      {
         stop();
      }
      
      internal function frame20() : *
      {
         stop();
      }
      
      internal function frame21() : *
      {
         stop();
      }
      
      internal function frame22() : *
      {
         stop();
      }
      
      internal function frame23() : *
      {
         stop();
      }
      
      internal function frame24() : *
      {
         stop();
      }
      
      internal function frame25() : *
      {
         stop();
      }
      
      internal function frame26() : *
      {
         stop();
      }
      
      internal function frame27() : *
      {
         stop();
      }
      
      internal function frame28() : *
      {
         stop();
      }
      
      internal function frame29() : *
      {
         stop();
      }
      
      internal function frame30() : *
      {
         stop();
      }
      
      internal function frame31() : *
      {
         stop();
      }
      
      internal function frame32() : *
      {
         stop();
      }
      
      internal function frame33() : *
      {
         stop();
      }
   }
}

