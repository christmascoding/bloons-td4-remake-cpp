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
   
   [Embed(source="/_assets/assets.swf", symbol="symbol2161")]
   public dynamic class areyousureyesno_581 extends MovieClip
   {
      
      public var donthitme:SimpleButton;
      
      public function areyousureyesno_581()
      {
         super();
         addFrameScript(0,this.frame1,4,this.frame5,16,this.frame17);
      }
      
      public function donothing(param1:MouseEvent) : *
      {
      }
      
      internal function frame1() : *
      {
         stop();
      }
      
      internal function frame5() : *
      {
         this.donthitme.addEventListener(MouseEvent.MOUSE_DOWN,this.donothing);
      }
      
      internal function frame17() : *
      {
         stop();
      }
   }
}

