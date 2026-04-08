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
   
   [Embed(source="/_assets/assets.swf", symbol="symbol944")]
   public dynamic class sandboxui_1 extends MovieClip
   {
      
      public var sendblues:SimpleButton;
      
      public var sendceramics:SimpleButton;
      
      public var sendleads:SimpleButton;
      
      public var sendcamos:SimpleButton;
      
      public var sendblacks:SimpleButton;
      
      public var sendbfbs:SimpleButton;
      
      public var sendrainbows:SimpleButton;
      
      public var sendgreens:SimpleButton;
      
      public var sendwhites:SimpleButton;
      
      public var sendreds:SimpleButton;
      
      public var sendpinks:SimpleButton;
      
      public var sendyellows:SimpleButton;
      
      public var sendzebras:SimpleButton;
      
      public var sendmoabs:SimpleButton;
      
      public function sandboxui_1()
      {
         super();
         addFrameScript(0,this.frame1);
      }
      
      public function clickHandler(param1:Event) : *
      {
         var _loc2_:* = param1.currentTarget.name;
         switch(_loc2_)
         {
            case "sendreds":
               §§push(0);
               break;
            case "sendblues":
               §§push(1);
               break;
            case "sendgreens":
               §§push(2);
               break;
            case "sendyellows":
               §§push(3);
               break;
            case "sendpinks":
               §§push(4);
               break;
            case "sendblacks":
               §§push(5);
               break;
            case "sendwhites":
               §§push(6);
               break;
            case "sendleads":
               §§push(7);
               break;
            case "sendzebras":
               §§push(8);
               break;
            case "sendrainbows":
               §§push(9);
               break;
            case "sendcamos":
               §§push(10);
               break;
            case "sendceramics":
               §§push(11);
               break;
            case "sendmoabs":
               §§push(12);
               break;
            default:
               if("sendbfbs" === _loc2_)
               {
                  §§push(13);
                  break;
               }
               §§push(14);
         }
         switch(§§pop())
         {
            case 0:
               parent.ABSTL(20,1,1);
               break;
            case 1:
               parent.ABSTL(20,2,1);
               break;
            case 2:
               parent.ABSTL(20,3,1);
               break;
            case 3:
               parent.ABSTL(20,4,1);
               break;
            case 4:
               parent.ABSTL(20,5,1);
               break;
            case 5:
               parent.ABSTL(10,6,1);
               break;
            case 6:
               parent.ABSTL(10,7,1);
               break;
            case 7:
               parent.ABSTL(10,8,1);
               break;
            case 8:
               parent.ABSTL(10,9,1);
               break;
            case 9:
               parent.ABSTL(10,10,1);
               break;
            case 10:
               parent.ABSTL(10,11,1);
               break;
            case 11:
               parent.ABSTL(5,12,1);
               break;
            case 12:
               parent.ABSTL(1,13,1);
               break;
            case 13:
               parent.ABSTL(1,14,1);
         }
      }
      
      internal function frame1() : *
      {
         this.sendreds.addEventListener(MouseEvent.CLICK,this.clickHandler);
         this.sendblues.addEventListener(MouseEvent.CLICK,this.clickHandler);
         this.sendgreens.addEventListener(MouseEvent.CLICK,this.clickHandler);
         this.sendyellows.addEventListener(MouseEvent.CLICK,this.clickHandler);
         this.sendpinks.addEventListener(MouseEvent.CLICK,this.clickHandler);
         this.sendblacks.addEventListener(MouseEvent.CLICK,this.clickHandler);
         this.sendwhites.addEventListener(MouseEvent.CLICK,this.clickHandler);
         this.sendleads.addEventListener(MouseEvent.CLICK,this.clickHandler);
         this.sendzebras.addEventListener(MouseEvent.CLICK,this.clickHandler);
         this.sendrainbows.addEventListener(MouseEvent.CLICK,this.clickHandler);
         this.sendcamos.addEventListener(MouseEvent.CLICK,this.clickHandler);
         this.sendceramics.addEventListener(MouseEvent.CLICK,this.clickHandler);
         this.sendmoabs.addEventListener(MouseEvent.CLICK,this.clickHandler);
         this.sendbfbs.addEventListener(MouseEvent.CLICK,this.clickHandler);
      }
   }
}

