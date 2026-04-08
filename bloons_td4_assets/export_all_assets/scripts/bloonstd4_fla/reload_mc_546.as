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
   
   [Embed(source="/_assets/assets.swf", symbol="symbol2036")]
   public dynamic class reload_mc_546 extends MovieClip
   {
      
      public function reload_mc_546()
      {
         super();
         addFrameScript(0,this.frame1,2001,this.frame2002);
      }
      
      internal function frame1() : *
      {
         stop();
      }
      
      internal function frame2002() : *
      {
         parent.parent.parent.parent.stormReady = true;
      }
   }
}

