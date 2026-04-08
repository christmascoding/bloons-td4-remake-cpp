package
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
   
   [Embed(source="/_assets/assets.swf", symbol="symbol324")]
   public dynamic class MonkeyAce extends Tower
   {
      
      public function MonkeyAce()
      {
         super();
         addFrameScript(0,this.frame1,1,this.frame2,2,this.frame3,3,this.frame4,4,this.frame5);
      }
      
      internal function frame1() : *
      {
         stop();
      }
      
      internal function frame2() : *
      {
         stop();
         inner.inner.gotoAndStop(2);
      }
      
      internal function frame3() : *
      {
         stop();
         inner.inner.gotoAndStop(3);
      }
      
      internal function frame4() : *
      {
         stop();
         inner.inner.gotoAndStop(4);
      }
      
      internal function frame5() : *
      {
         stop();
         inner.inner.gotoAndStop(5);
      }
   }
}

