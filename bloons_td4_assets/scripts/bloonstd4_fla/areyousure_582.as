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
   
   [Embed(source="/_assets/assets.swf", symbol="symbol2160")]
   public dynamic class areyousure_582 extends MovieClip
   {
      
      public var confirmquit:SimpleButton;
      
      public var cancelquit:SimpleButton;
      
      public function areyousure_582()
      {
         super();
         addFrameScript(0,this.frame1);
      }
      
      public function quitgame(param1:Event) : *
      {
         parent.gotoAndStop(1);
         parent.parent.yesimsure();
      }
      
      public function cancel(param1:Event) : *
      {
         parent.gotoAndStop(1);
      }
      
      internal function frame1() : *
      {
         this.confirmquit.addEventListener(MouseEvent.CLICK,this.quitgame);
         this.cancelquit.addEventListener(MouseEvent.CLICK,this.cancel);
      }
   }
}

