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
   
   [Embed(source="/_assets/assets.swf", symbol="symbol1350")]
   public dynamic class gouprank_mc_127 extends MovieClip
   {
      
      public var inner:MovieClip;
      
      public var donthitme:SimpleButton;
      
      public function gouprank_mc_127()
      {
         super();
         addFrameScript(0,this.frame1,1,this.frame2,15,this.frame16);
      }
      
      internal function frame1() : *
      {
         stop();
         visible = false;
      }
      
      internal function frame2() : *
      {
         visible = true;
         this.inner.newrank_txt.text = parent.userProfile.data.userRank;
         if(parent.NK_Items["maxrank"] == 1)
         {
            this.inner.buymaxrank_btn.visible = false;
         }
      }
      
      internal function frame16() : *
      {
         stop();
         this.inner.pulse_mc.visible = true;
      }
   }
}

