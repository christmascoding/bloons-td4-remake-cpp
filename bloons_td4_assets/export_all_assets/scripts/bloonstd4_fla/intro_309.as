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
   
   [Embed(source="/_assets/assets.swf", symbol="symbol1470")]
   public dynamic class intro_309 extends MovieClip
   {
      
      public var done:*;
      
      public function intro_309()
      {
         super();
         addFrameScript(0,this.frame1,198,this.frame199);
      }
      
      internal function frame1() : *
      {
         this.done = false;
      }
      
      internal function frame199() : *
      {
         stop();
         this.done = true;
      }
   }
}

