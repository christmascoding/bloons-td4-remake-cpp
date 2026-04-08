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
   
   [Embed(source="/_assets/assets.swf", symbol="symbol2208")]
   public dynamic class createAccountPrompt_598 extends MovieClip
   {
      
      public var cancelbtn:SimpleButton;
      
      public var donthitme:SimpleButton;
      
      public function createAccountPrompt_598()
      {
         super();
         addFrameScript(0,this.frame1);
      }
      
      public function donothing(param1:MouseEvent) : *
      {
      }
      
      public function cancelchoose(param1:MouseEvent) : *
      {
         visible = false;
      }
      
      internal function frame1() : *
      {
         this.donthitme.addEventListener(MouseEvent.MOUSE_DOWN,this.donothing);
         this.cancelbtn.addEventListener(MouseEvent.MOUSE_DOWN,this.cancelchoose);
      }
   }
}

