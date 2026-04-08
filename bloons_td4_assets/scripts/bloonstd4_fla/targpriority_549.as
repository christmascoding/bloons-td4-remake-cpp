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
   
   [Embed(source="/_assets/assets.swf", symbol="symbol2065")]
   public dynamic class targpriority_549 extends MovieClip
   {
      
      public var ai_first:MovieClip;
      
      public var ai_high:MovieClip;
      
      public var ai_low:MovieClip;
      
      public var ai_last:MovieClip;
      
      public function targpriority_549()
      {
         super();
         addFrameScript(0,this.frame1);
      }
      
      public function setAIMode(param1:Event) : *
      {
         var _loc2_:String = param1.currentTarget.name.substr(3);
         this.setAIModeDo(_loc2_);
      }
      
      public function setAIModeDo(param1:String) : *
      {
         parent.parent.currentTower.AImode = param1;
         this.ai_first.gotoAndStop(1);
         this.ai_last.gotoAndStop(1);
         this.ai_high.gotoAndStop(1);
         this.ai_low.gotoAndStop(1);
         this["ai_" + param1].gotoAndStop(2);
      }
      
      internal function frame1() : *
      {
         stop();
         this.ai_first.addEventListener(MouseEvent.CLICK,this.setAIMode);
         this.ai_last.addEventListener(MouseEvent.CLICK,this.setAIMode);
         this.ai_high.addEventListener(MouseEvent.CLICK,this.setAIMode);
         this.ai_low.addEventListener(MouseEvent.CLICK,this.setAIMode);
      }
   }
}

