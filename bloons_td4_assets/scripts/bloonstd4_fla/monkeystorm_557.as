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
   
   [Embed(source="/_assets/assets.swf", symbol="symbol2082")]
   public dynamic class monkeystorm_557 extends MovieClip
   {
      
      public function monkeystorm_557()
      {
         super();
         addFrameScript(0,this.frame1,15,this.frame16,30,this.frame31);
      }
      
      internal function frame1() : *
      {
         stop();
      }
      
      internal function frame16() : *
      {
         parent.stormReady = false;
         parent.doStormHittest();
      }
      
      internal function frame31() : *
      {
      }
   }
}

