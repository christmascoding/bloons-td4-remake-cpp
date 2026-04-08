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
   
   [Embed(source="/_assets/assets.swf", symbol="symbol1033")]
   public dynamic class menu_bg_tab3_52 extends MovieClip
   {
      
      public var everything:SimpleButton;
      
      public var crystalball:SimpleButton;
      
      public var fragbombstoggle:MovieClip;
      
      public var explosivedarttoggle:MovieClip;
      
      public var digitalamplify:SimpleButton;
      
      public var maxrank:SimpleButton;
      
      public var doublecash:SimpleButton;
      
      public var dreadnaught:SimpleButton;
      
      public var doublerang:SimpleButton;
      
      public var explosivedart:SimpleButton;
      
      public var healthybananastoggle:MovieClip;
      
      public var dreadnaughttoggle:MovieClip;
      
      public var buyextracash:SimpleButton;
      
      public var fragbombs:SimpleButton;
      
      public var buyeverything:MovieClip;
      
      public var monkeytycoontoggle:MovieClip;
      
      public var healthybananas:SimpleButton;
      
      public var digitalamplifytoggle:MovieClip;
      
      public var crystalballtoggle:MovieClip;
      
      public var doublerangtoggle:MovieClip;
      
      public var changetab_btn2:SimpleButton;
      
      public var changetab_btn3:SimpleButton;
      
      public var changetab_btn1:SimpleButton;
      
      public var monkeytycoon:SimpleButton;
      
      public var buymaxrank:SimpleButton;
      
      public function menu_bg_tab3_52()
      {
         super();
         addFrameScript(0,this.frame1);
      }
      
      public function resetUpgrades() : *
      {
         this.fragbombstoggle.gotoAndStop(1);
         this.doublerangtoggle.gotoAndStop(1);
         this.explosivedarttoggle.gotoAndStop(1);
         this.crystalballtoggle.gotoAndStop(1);
         this.dreadnaughttoggle.gotoAndStop(1);
         this.digitalamplifytoggle.gotoAndStop(1);
         this.monkeytycoontoggle.gotoAndStop(1);
         this.healthybananastoggle.gotoAndStop(1);
         this.doButtonUnlocks();
      }
      
      public function doToggleClick(param1:Event) : *
      {
         var _loc2_:String = param1.currentTarget.name;
         var _loc3_:String = _loc2_.substring(0,_loc2_.length - 6);
         if(param1.currentTarget.currentFrame == 2)
         {
            parent.parent.deactivateMochiBooster(_loc3_);
            param1.currentTarget.gotoAndStop(3);
         }
         else
         {
            parent.parent.activateMochiBooster(_loc3_);
            param1.currentTarget.gotoAndStop(2);
         }
      }
      
      public function doButtonUnlocks() : *
      {
         if(parent.parent.NK_Items.everything == 1)
         {
            this.everything.visible = false;
         }
         else
         {
            this.everything.visible = true;
            this.everything.addEventListener(MouseEvent.CLICK,this.buyItemClick);
         }
         if(parent.parent.NK_Items.doublecash == 1)
         {
            this.doublecash.visible = false;
         }
         else
         {
            this.doublecash.visible = true;
            this.doublecash.addEventListener(MouseEvent.CLICK,this.buyItemClick);
         }
         if(parent.parent.NK_Items.maxrank == 1)
         {
            this.maxrank.visible = false;
         }
         else
         {
            this.maxrank.visible = true;
            this.maxrank.addEventListener(MouseEvent.CLICK,this.buyItemClick);
         }
         if(parent.parent.NK_Items.doublerang == 1)
         {
            this.doublerang.visible = false;
            this.doublerangtoggle.gotoAndStop(2);
         }
         else
         {
            this.doublerang.visible = true;
            this.doublerang.addEventListener(MouseEvent.CLICK,this.buyItemClick);
         }
         if(parent.parent.NK_Items.explosivedart == 1)
         {
            this.explosivedart.visible = false;
            this.explosivedarttoggle.gotoAndStop(2);
         }
         else
         {
            this.explosivedart.visible = true;
            this.explosivedart.addEventListener(MouseEvent.CLICK,this.buyItemClick);
         }
         if(parent.parent.NK_Items.fragbombs == 1)
         {
            this.fragbombs.visible = false;
            this.fragbombstoggle.gotoAndStop(2);
         }
         else
         {
            this.fragbombs.visible = true;
            this.fragbombs.addEventListener(MouseEvent.CLICK,this.buyItemClick);
         }
         if(parent.parent.NK_Items.crystalball == 1)
         {
            this.crystalball.visible = false;
            this.crystalballtoggle.gotoAndStop(2);
         }
         else
         {
            this.crystalball.visible = true;
            this.crystalball.addEventListener(MouseEvent.CLICK,this.buyItemClick);
         }
         if(parent.parent.NK_Items.dreadnaught == 1)
         {
            this.dreadnaught.visible = false;
            this.dreadnaughttoggle.gotoAndStop(2);
         }
         else
         {
            this.dreadnaught.visible = true;
            this.dreadnaught.addEventListener(MouseEvent.CLICK,this.buyItemClick);
         }
         if(parent.parent.NK_Items.digitalamplify == 1)
         {
            this.digitalamplify.visible = false;
            this.digitalamplifytoggle.gotoAndStop(2);
         }
         else
         {
            this.digitalamplify.visible = true;
            this.digitalamplify.addEventListener(MouseEvent.CLICK,this.buyItemClick);
         }
         if(parent.parent.NK_Items.monkeytycoon == 1)
         {
            this.monkeytycoon.visible = false;
            this.monkeytycoontoggle.gotoAndStop(2);
         }
         else
         {
            this.monkeytycoon.visible = true;
            this.monkeytycoon.addEventListener(MouseEvent.CLICK,this.buyItemClick);
         }
         if(parent.parent.NK_Items.healthybananas == 1)
         {
            this.healthybananas.visible = false;
            this.healthybananastoggle.gotoAndStop(2);
         }
         else
         {
            this.healthybananas.visible = true;
            this.healthybananas.addEventListener(MouseEvent.CLICK,this.buyItemClick);
         }
      }
      
      public function buyItemClick(param1:Event) : *
      {
         parent.parent.showItemStore(param1.currentTarget.name);
      }
      
      internal function frame1() : *
      {
         this.doublerangtoggle.addEventListener(MouseEvent.CLICK,this.doToggleClick);
         this.explosivedarttoggle.addEventListener(MouseEvent.CLICK,this.doToggleClick);
         this.crystalballtoggle.addEventListener(MouseEvent.CLICK,this.doToggleClick);
         this.dreadnaughttoggle.addEventListener(MouseEvent.CLICK,this.doToggleClick);
         this.digitalamplifytoggle.addEventListener(MouseEvent.CLICK,this.doToggleClick);
         this.monkeytycoontoggle.addEventListener(MouseEvent.CLICK,this.doToggleClick);
         this.healthybananastoggle.addEventListener(MouseEvent.CLICK,this.doToggleClick);
         this.fragbombstoggle.addEventListener(MouseEvent.CLICK,this.doToggleClick);
      }
   }
}

